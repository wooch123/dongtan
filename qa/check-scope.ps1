# Run from either feature branch after git fetch origin. Requires only Git.
param([string]$Base = 'origin/main')
$ErrorActionPreference = 'Stop'
function Read-GitLines {
    $lines = & git -c core.quotepath=false @args
    if ($LASTEXITCODE -ne 0) { throw "git $args failed" }
    $lines
}

Push-Location -LiteralPath (Join-Path $PSScriptRoot '..')
try {
    $branch = Read-GitLines branch --show-current
    $common = Read-GitLines merge-base $Base HEAD
    $paths = switch -Exact ($branch) {
        'work/mobility' {
            '^src/mobility/'
            '^assets/mobility/'
            '^assets/(streets\.map|district\.bin|(body|wheel)\d+\.bin)$'
            '^assets/surfaces/(00|01|10|1[2-9]|2[012])-[012]\.jpg$'
            '^qa/mobility/'
            '^docs/mobility/'
        }
        'work/places' {
            '^src/places/'
            '^assets/(places|rooms)/'
            '^assets/crown\d+\.bin$'
            '^assets/surfaces/((0[2-9]|11|23)-[012]|(jacaranda_tree|island_tree_02)_(diff|alpha))\.jpg$'
            '^qa/places/'
            '^docs/places/'
        }
        default { throw 'Switch to work/mobility or work/places before checking scope.' }
    }
    # Disable rename detection so a move across the boundary checks both ends.
    $changed = @(
        Read-GitLines diff --no-renames --name-only $common HEAD --
        Read-GitLines diff --no-renames --name-only --cached --
        Read-GitLines diff --no-renames --name-only --
        Read-GitLines ls-files --others --exclude-standard
    ) | Sort-Object -Unique
    $allowed = $paths -join '|'
    $outside = @($changed | Where-Object { $_ -cnotmatch $allowed })
    if ($outside.Count) {
        $outside | ForEach-Object { Write-Host "Outside $branch - $_" }
        throw 'Review shared changes separately. No files were changed.'
    }
    Write-Host "OK $branch - $(@($changed).Count) paths checked against $Base"
} finally {
    Pop-Location
}
