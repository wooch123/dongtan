# Sample the tested process only. Run from a quiet desktop or keep the
# same other workloads running across launches. No administrator required.
[CmdletBinding()]
param(
    [ValidateRange(1,20)][int]$Runs=2,
    [switch]$NoSunCache,
    [switch]$FromFirst,
    [switch]$Strict
)
$ErrorActionPreference='Stop'
$root=Split-Path -Parent $PSScriptRoot
$motion=Join-Path $root 'build\motion.exe'
if(!(Test-Path -LiteralPath $motion -PathType Leaf)){throw 'Build first with .\build.cmd motion'}
$dest=Join-Path $root ('logs\estate-{0}-{1}' -f (Get-Date -Format 'yyyyMMdd-HHmmss-fff'),$PID)
New-Item -ItemType Directory -Path $dest -Force | Out-Null
$flags=@('--estates','--compact-textures','--geometry-memory')
if($FromFirst){$flags+='--from-first'}
if($NoSunCache){$flags+='--no-sun-cache'}
$csvOptions=@{}
if($PSVersionTable.PSVersion.Major -lt 6){$csvOptions.NoTypeInformation=$true}
$misses=0
Write-Output "Local reports in $dest"
for($run=1;$run -le $Runs;$run++){
    $file=Join-Path $dest "run-$run.txt"
    $proc=Start-Process -FilePath $motion -ArgumentList $flags -WorkingDirectory $root -WindowStyle Hidden -PassThru -RedirectStandardOutput $file -RedirectStandardError "$file.err"
    $capture=$true
    $peak=$null
    try {
        while(!$proc.WaitForExit(3000)){
            if(!$capture){continue}
            try {
                $samples=Get-CimInstance -ClassName Win32_PerfFormattedData_GPUPerformanceCounters_GPUProcessMemory -Filter "Name LIKE 'pid_$($proc.Id)_%'" | Where-Object { $_.Name -like "pid_$($proc.Id)_*" }
                foreach($s in $samples){
                    $nonlocal=[math]::Round($s.NonLocalUsage/1MB,1)
                    if($null -eq $peak -or $nonlocal -gt $peak){$peak=$nonlocal}
                    [pscustomobject]@{
                        Time=Get-Date -Format o
                        Adapter=$s.Name
                        LocalMiB=[math]::Round($s.LocalUsage/1MB,1)
                        NonLocalMiB=$nonlocal
                        DedicatedMiB=[math]::Round($s.DedicatedUsage/1MB,1)
                        SharedMiB=[math]::Round($s.SharedUsage/1MB,1)
                    } | Export-Csv -Path "$file.csv" -Append -Encoding utf8 @csvOptions
                }
            }catch{
                Write-Warning "Counters unavailable. Continuing route $run. $($_.Exception.Message)"
                $capture=$false
            }
        }
        $proc.WaitForExit()
        if($proc.ExitCode){throw "Route $run exited with $($proc.ExitCode). See $file.err"}
    }finally{$proc.Dispose()}
    $summary=Get-Content -LiteralPath $file -Tail 1
    if($summary -notmatch '^2700 frames over .*over 25ms (\d+)$'){throw "Missing estate summary in $file"}
    $misses+=[int]$Matches[1]
    $records=Get-Content -LiteralPath $file
    $pages=@($records -match '^Geometry stop=\d+ pages=\d+ .* video=\d+ shared=\d+ evicted=\d+ unknown=\d+ ')
    if($pages.Count -ne 9){throw "Missing geometry samples in $file. Rebuild with .\build.cmd motion"}
    if($FromFirst){
        $inputs=@($records -match '^Input stop=\d+ first_ms=\S+ first120_max=\S+ first120_over25=\d+$')
        if($inputs.Count -ne 9){throw "Missing first-input samples in $file. Rebuild with .\build.cmd motion"}
        Write-Output $inputs[0]
    }
    $unconfirmed=@($pages -notmatch ' shared=0 evicted=0 unknown=0 ').Count
    Write-Output "Run $run samples without full video residency $unconfirmed of 9"
    if($null -eq $peak){$peak='NA'}
    Write-Output "Run $run peak nonlocal MiB $peak"
    Get-Content -LiteralPath $file -TotalCount 1
    Write-Output $summary
}
if($Strict -and $misses){throw "$misses frames exceeded 25 ms across $Runs runs"}
