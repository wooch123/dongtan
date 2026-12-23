#pragma once
#include "../world.hpp"
#include <string_view>

namespace village::mobility::parking_sign {
// Small vector lettering for parking signs. It has no font dependency
// and leaves the shared shop atlas and its directory numbers untouched.
struct Letter {
    World& w;
    V p,right;
    float top,size;
    Paint color;
    V down{}; // Optional pavement direction, including the vertical stretch.
    void line(float x,float y,float xx,float yy){
        V a{x,y},b{xx,yy},d=(b-a).unit(),r=d.left()*.49f;
        a=a-d*.32f;b=b+d*.32f;
        auto pt=[&](V q){
            V pos=p+right*((q.x-5)*size*.1f);
            if(dot(down,down)==0)return P{pos,top-q.z*size*.1f};
            pos=pos+down*(q.z*size*.1f);
            return P{pos,w.ground(pos)+top};
        };
        w.quad(pt(a-r),pt(b-r),pt(b+r),pt(a+r),color);
    }
    void ring(float x,float y,float rx,float ry){
        for(int i=0;i<12;i++){
            float a=pi*i/6,b=pi*(i+1)/6;
            line(x+rx*cosf(a),y+ry*sinf(a),x+rx*cosf(b),y+ry*sinf(b));
        }
    }
    void glyph(wchar_t c){
        auto vowel=[&](float h){line(7.6f,.4f,7.6f,h);line(7.6f,h*.51f,9.4f,h*.51f);};
        auto jieut=[&](float x,float y,float width,float h){
            line(x,y,x+width,y);line(x+width*.54f,y,x,y+h);
            line(x+width*.36f,y+h*.35f,x+width,y+h);
        };
        switch(c){
        case L'화':
            line(2.4f,.7f,4.2f,.7f);line(.8f,2.2f,5.9f,2.2f);
            ring(3.35f,4.48f,2.1f,1.37f);line(3.35f,5.9f,3.35f,8);
            line(.39f,8.36f,6.48f,7.81f);vowel(9.5f);break;
        case L'성':
            line(3.31f,.5f,.7f,5.2f);line(2.7f,1.8f,5.7f,4.86f);
            line(5.44f,2.44f,8.43f,2.44f);line(8.43f,.4f,8.43f,5.77f);
            ring(5.28f,7.85f,3.06f,1.6f);break;
        case L'특':
            line(1.6f,.47f,8.43f,.47f);line(1.6f,.47f,1.6f,4.1f);
            line(1.6f,2.24f,8.26f,2.24f);line(1.6f,4.1f,8.43f,4.1f);
            line(.48f,5.8f,9.53f,5.8f);line(1.54f,7.42f,8.29f,7.42f);
            line(8.29f,7.42f,8.29f,9.6f);break;
        case L'례':
            line(.61f,1.21f,3.74f,1.21f);line(3.74f,1.21f,3.74f,4.49f);
            line(.61f,4.49f,3.74f,4.49f);line(.61f,4.49f,.61f,8);
            line(.61f,8,4.48f,7.76f);line(6.47f,.61f,6.47f,8.97f);
            line(4.76f,3,6.47f,3);line(4.76f,5.77f,6.47f,5.77f);
            line(9.1f,.4f,9.1f,9.52f);break;
        case L'폐':
            line(.4f,1.95f,4.41f,1.95f);line(.32f,7.72f,4.63f,7.64f);
            line(1.25f,2.06f,1.25f,7.51f);line(3.49f,2.06f,3.49f,7.51f);
            line(4.73f,3.54f,6.53f,3.54f);line(4.73f,5.86f,6.53f,5.86f);
            line(6.53f,.74f,6.53f,9.16f);line(9.12f,.38f,9.12f,9.54f);break;
        case L'시':
            line(3.74f,1.23f,.65f,8.06f);line(3.02f,3.02f,6.4f,7.85f);
            line(8.63f,.44f,8.63f,9.51f);break;
        case L'급':
            line(1.54f,.6f,8.26f,.6f);line(8.26f,.6f,8.26f,3.7f);
            line(.5f,4.3f,9.5f,4.3f);line(1.78f,5.77f,1.78f,9.5f);
            line(8.22f,5.77f,8.22f,9.5f);line(1.78f,7.3f,8.22f,7.3f);
            line(1.78f,9.5f,8.22f,9.5f);break;
        case L'변':
            line(.85f,.64f,.85f,5.7f);line(4.58f,.64f,4.58f,5.7f);
            line(.85f,3,4.58f,3);line(.85f,5.7f,4.58f,5.7f);
            line(5.02f,1.76f,8.25f,1.76f);line(5.02f,4.24f,8.25f,4.24f);
            line(8.25f,.42f,8.25f,7.17f);line(2.2f,7.09f,2.2f,9.4f);
            line(2.2f,9.4f,8.65f,9.4f);break;
        case L'는':
            line(1.65f,.54f,1.65f,3.5f);line(1.65f,3.5f,8.37f,3.5f);
            line(.5f,5.32f,9.5f,5.32f);line(1.65f,7,1.65f,9.46f);
            line(1.65f,9.46f,8.37f,9.46f);break;
        case L'가':
            line(.6f,1.53f,5.14f,1.53f);line(5.14f,1.53f,4.6f,5.24f);
            line(4.6f,5.24f,.76f,8.13f);vowel(9.62f);break;
        case L'능':
            line(1.92f,.53f,1.92f,3.21f);line(1.92f,3.21f,8.28f,3.21f);
            line(.55f,5.08f,9.47f,5.08f);ring(5,7.99f,3.06f,1.56f);break;
        case L'수':
            line(5.18f,.54f,4.66f,2.51f);line(4.66f,2.51f,1.18f,4.65f);
            line(4.88f,2.12f,8.82f,4.57f);line(.54f,6.26f,9.46f,6.26f);
            line(5,6.26f,5,9.66f);break;
        case L'대':
            line(.8f,1.14f,4.46f,1.14f);line(.8f,1.14f,.8f,8);
            line(.8f,8,4.68f,7.6f);line(6.18f,.72f,6.18f,9);
            line(6.18f,4.63f,9,4.63f);line(9,.49f,9,9.51f);break;
        case L'횡':
            line(2.46f,.22f,4.15f,.22f);line(.65f,1.51f,5.88f,1.51f);
            ring(3.3f,3.14f,1.99f,.83f);line(3.3f,3.98f,3.3f,5.46f);
            line(.28f,5.65f,6.45f,5.34f);line(8.39f,.24f,8.39f,6.05f);
            ring(5.f,8.01f,3.11f,1.55f);break;
        case L'단':
            line(.9f,.86f,5.38f,.86f);line(.9f,.86f,.9f,5.5f);
            line(.9f,5.5f,5.38f,5.5f);vowel(6.68f);
            line(1.99f,6.93f,1.99f,9.39f);line(1.99f,9.39f,8.56f,9.39f);break;
        case L'보':
            line(1.85f,.56f,1.85f,5.46f);line(8.15f,.56f,8.15f,5.46f);
            line(1.85f,2.86f,8.15f,2.86f);line(1.85f,5.46f,8.15f,5.46f);
            line(5,5.46f,5,9.04f);line(.46f,9.04f,9.54f,9.04f);break;
        case L'도':
            line(1.88f,.78f,8.14f,.78f);line(1.88f,.78f,1.88f,5.4f);
            line(1.88f,5.4f,8.14f,5.4f);line(5,5.4f,5,9.04f);
            line(.46f,9.04f,9.54f,9.04f);break;
        case L'민':case L'인':
            if(c==L'민'){
                for(float x:{.99f,5.24f})line(x,1,x,5.11f);
                for(float y:{1.f,5.11f})line(.99f,y,5.24f,y);
            }else ring(3.18f,3.02f,2.29f,2.06f);
            line(8.39f,.47f,8.39f,6.52f);
            line(2.07f,6.85f,2.07f,9.26f);line(2.07f,9.26f,8.72f,9.26f);break;
        case L'원':
            ring(3.47f,1.99f,2.28f,1.41f);
            line(.33f,4.61f,6.63f,4.61f);line(3.58f,4.62f,3.58f,6.43f);
            line(5.68f,6.01f,8.39f,6.01f);line(8.39f,.47f,8.39f,7.1f);
            line(2.07f,7.24f,2.07f,9.26f);line(2.07f,9.26f,8.72f,9.26f);break;
        case L'외':
            ring(3.33f,3.04f,2.28f,2.12f);line(3.33f,5.16f,3.33f,7.86f);
            line(.32f,8.11f,6.63f,7.68f);line(8.43f,.48f,8.43f,9.43f);break;
        case L'정':
            jieut(.8f,.9f,4.63f,4.29f);line(5.59f,2.81f,8.49f,2.81f);
            line(8.49f,.49f,8.49f,5.9f);ring(5,7.9f,3.02f,1.56f);break;
        case L'금':
            line(1.45f,.73f,8.27f,.73f);line(8.27f,.73f,8.27f,3.84f);
            line(.32f,4.51f,9.68f,4.51f);
            for(float x:{1.78f,8.22f})line(x,6.23f,x,9.39f);
            for(float y:{6.23f,9.39f})line(1.78f,y,8.22f,y);break;
        case L'지':jieut(.55f,1.36f,5.98f,6.53f);line(8.75f,.46f,8.75f,9.49f);break;
        case L'소':
            for(float x:{.96f,9.04f})line(5,.68f,x,5.19f);
            line(5,5.39f,5,8.83f);line(.55f,8.83f,9.45f,8.83f);break;
        case L'일':
            ring(3.5f,2.37f,2.47f,1.81f);line(8.12f,.31f,8.12f,4.96f);
            line(1.91f,5.88f,8.13f,5.88f);line(8.13f,5.88f,8.13f,7.65f);
            line(1.91f,7.65f,8.13f,7.65f);line(1.91f,7.65f,1.91f,9.51f);
            line(1.91f,9.51f,8.44f,9.51f);break;
        case L'통':
            line(1.8f,.38f,8.22f,.38f);line(1.8f,1.84f,8.09f,1.84f);
            line(1.8f,.38f,1.8f,3.23f);line(1.8f,3.23f,8.22f,3.23f);
            line(5,3.24f,5,5.18f);line(.44f,5.18f,9.56f,5.18f);
            ring(5,7.89f,3.04f,1.61f);break;
        case L'행':
            line(1.78f,.27f,3.57f,.27f);line(.43f,1.6f,4.91f,1.6f);
            ring(2.66f,3.84f,1.73f,1.38f);line(6.42f,.39f,6.42f,5.55f);
            line(6.42f,2.91f,8.77f,2.91f);line(8.77f,.32f,8.77f,5.98f);
            ring(5,7.94f,3.02f,1.58f);break;
        case L'방':
            for(float x:{1.f,5.f})line(x,.7f,x,5.17f);
            for(float y:{2.79f,5.17f})line(1,y,5,y);
            vowel(5.8f);ring(5,7.9f,3.06f,1.61f);break;
        case L'의':
            ring(3.75f,3.73f,2.64f,2.75f);line(.6f,8.46f,7.07f,8.16f);
            line(8.67f,.42f,8.67f,9.5f);break;
        case L'출':
            line(3.5f,.32f,6.5f,.32f);jieut(1,1.67f,8,1.95f);line(.44f,4.73f,9.56f,4.73f);
            line(5,4.73f,5,6);line(2,6.1f,8,6.1f);line(8,6.1f,8,7.69f);
            line(2,7.69f,8,7.69f);line(2,7.69f,2,9.44f);line(2,9.44f,8,9.44f);break;
        case L'동':
            line(1.8f,.55f,8.2f,.55f);line(1.8f,.55f,1.8f,3.18f);
            line(1.8f,3.18f,8.2f,3.18f);line(5,3.18f,5,5.03f);
            line(.44f,5.03f,9.56f,5.03f);ring(5,7.89f,3.04f,1.64f);break;
        case L'로':
            for(float y:{.7f,3.28f,5.86f})line(1.71f,y,8.29f,y);
            line(8.29f,.7f,8.29f,3.28f);line(1.71f,3.28f,1.71f,5.86f);
            line(5,5.86f,5,9.19f);line(.44f,9.19f,9.56f,9.19f);break;
        case L'신':line(3.1f,.75f,2.6f,3.4f);line(2.6f,3.4f,.56f,5.7f);line(2.8f,2.87f,5.7f,5.4f);
            line(8.18f,.42f,8.18f,6.44f);line(2,6.9f,2,9.25f);line(2,9.25f,8.53f,9.25f);break;
        case L'용':ring(5,1.86f,2.74f,1.43f);for(float x:{3.22f,6.78f})line(x,3,x,5.13f);
            line(.48f,5.13f,9.52f,5.13f);ring(5,7.89f,3.04f,1.64f);break;
        case L'카':line(.8f,1.37f,5.1f,1.37f);line(5.1f,1.37f,4.5f,5.25f);line(.76f,4.37f,4.76f,4.37f);
            line(4.5f,5.25f,1.17f,8.56f);vowel(9.5f);break;
        case L'드':line(1.61f,1.36f,8.38f,1.36f);line(1.61f,1.36f,1.61f,5.82f);
            line(1.61f,5.82f,8.38f,5.82f);line(.4f,8.62f,9.6f,8.62f);break;
        case L'결':line(.6f,.7f,4.5f,.7f);line(4.5f,.7f,4.25f,2.5f);line(4.25f,2.5f,.85f,4.38f);
            for(float y:{1.34f,3.22f})line(5.66f,y,8.23f,y);line(8.23f,.34f,8.23f,4.5f);
            for(float y:{5.72f,7.56f,9.4f})line(2,y,8.25f,y);line(8.25f,5.72f,8.25f,7.56f);
            line(2,7.56f,2,9.4f);break;
        case L'전':jieut(.62f,1.1f,4.86f,4.44f);line(5.34f,3.22f,8.13f,3.22f);
            line(8.13f,.3f,8.13f,6.62f);line(2,6.95f,2,9.38f);line(2,9.38f,8.51f,9.38f);break;
        case L'쌍':
            for(float x:{1.77f,4.47f}){
                line(x,.76f,x-.22f,3.04f);line(x-.22f,3.04f,x-1.38f,5.27f);
                line(x-.12f,2.85f,x+1.2f,5.03f);
            }
            vowel(5.7f);ring(5,8,3.05f,1.62f);break;
        case L'플':
            for(float y:{.49f,3.07f})line(1.58f,y,8.42f,y);
            for(float x:{3.12f,6.88f})line(x,.5f,x,3.07f);
            line(.47f,4.62f,9.53f,4.62f);
            for(float y:{6.17f,7.85f,9.53f})line(1.85f,y,8.15f,y);
            line(8.15f,6.17f,8.15f,7.85f);line(1.85f,7.85f,1.85f,9.53f);break;
        case L'래':
            for(float y:{1.41f,4.73f,8.06f})line(.56f,y,4.19f,y);
            line(4.19f,1.41f,4.19f,4.73f);line(.56f,4.73f,.56f,8.06f);
            line(6.23f,.76f,6.23f,9.04f);line(6.23f,4.39f,8.92f,4.39f);
            line(8.92f,.39f,8.92f,9.61f);break;
        case L'씨':
            for(float x:{2.14f,5.42f}){
                line(x,1.11f,x,3.39f);
                for(float d:{-1.f,1.f})line(x,3.39f,x+d*1.41f,7.87f);
            }
            line(8.67f,.42f,8.67f,9.58f);break;
        case L'러':
            for(float y:{1.41f,4.73f,8.06f})line(.56f,y,5.04f,y);
            line(5.04f,1.41f,5.04f,4.73f);line(.56f,4.73f,.56f,8.06f);
            line(5.97f,4.11f,8.32f,4.11f);line(8.32f,.39f,8.32f,9.61f);break;
        case L'티':
            for(float y:{1.28f,4.69f,8.12f})line(1.03f,y,5.67f,y);
            line(1.03f,1.28f,1.03f,8.12f);line(8.52f,.42f,8.52f,9.58f);break;
        case L'넘':
            line(.85f,.76f,.85f,4.45f);line(.85f,4.45f,5.43f,4.45f);
            line(5.34f,2.47f,8.14f,2.47f);line(8.14f,.32f,8.14f,5.01f);
            for(float y:{6.28f,9.44f})line(1.86f,y,8.09f,y);
            for(float x:{1.86f,8.09f})line(x,6.28f,x,9.44f);break;
        case L'다':line(1,1,5.4f,1);line(1,1,1,8);line(1,8,5.5f,8);vowel(9.6f);break;
        case L'은':ring(5,2.2f,2.94f,1.68f);line(.6f,5.45f,9.4f,5.45f);line(2,7,2,9.4f);line(2,9.4f,8.6f,9.4f);break;
        case L'공':line(1.7f,.6f,8,.6f);line(8,.6f,7.8f,3.4f);line(4.5f,2.3f,4.5f,4.7f);
            line(.5f,4.7f,9.5f,4.7f);ring(5,7.93f,2.98f,1.61f);break;
        case L'영':ring(2.85f,2.95f,2.14f,2.28f);line(8.4f,.4f,8.4f,5.86f);
            for(float y:{1.7f,4.1f})line(6.2f,y,8.4f,y);ring(5.2f,7.97f,3.02f,1.65f);break;
        case L'주':jieut(1.4f,.94f,7.2f,3.3f);line(.5f,6,9.5f,6);line(5,6,5,9.7f);break;
        case L'차':line(2,.8f,4,.8f);jieut(.7f,2.6f,4.93f,5.56f);vowel(9.6f);break;
        case L'장':jieut(.7f,.9f,4.95f,4.35f);vowel(5.7f);ring(5,8,3.05f,1.62f);break;
        case L'애':
            ring(2.45f,4.83f,1.88f,3.02f);
            for(float x:{6.14f,9.04f})line(x,.48f,x,9.54f);
            line(6.14f,4.46f,9.04f,4.46f);break;
        case L'역':
            ring(2.96f,3.22f,2.24f,2.28f);
            for(float y:{1.84f,4.18f})line(5.44f,y,8.45f,y);
            line(8.45f,.39f,8.45f,5.91f);
            line(1.65f,6.83f,8.45f,6.83f);line(8.45f,6.83f,8.45f,9.61f);break;
        case L'제':jieut(.3f,1.46f,4.25f,6.4f);line(4.6f,4.1f,6.3f,4.1f);
            line(6.3f,.91f,6.3f,8.7f);line(9,.25f,9,9.5f);break;
        case L'한':line(2,.5f,4,.5f);line(.4f,2,5.65f,2);ring(3,4.47f,1.95f,1.44f);
            vowel(7);line(2,7.3f,2,9.35f);line(2,9.35f,8.5f,9.35f);break;
        case L'높':line(2,.36f,2,2.56f);line(2,2.56f,8,2.56f);line(5,2.56f,5,4.58f);
            line(.45f,4.58f,9.55f,4.58f);for(float y:{6.46f,9.4f})line(1.55f,y,8.45f,y);
            for(float x:{3.29f,6.71f})line(x,6.46f,x,9.4f);break;
        case L'이':ring(3.55f,4.6f,2.43f,3.62f);line(8.65f,.33f,8.65f,9.63f);break;
        case L'2':line(2,2.3f,3,1);line(3,1,7,1);line(7,1,8,3.7f);line(8,3.7f,2,9);line(2,9,8,9);break;
        case L'.':line(4.5f,8.9f,5.5f,8.9f);break;
        case L'4':line(7,1,1,6.5f);line(1,6.5f,8.85f,6.5f);line(7,1,7,9.45f);break;
        case L'H':line(1.55f,1,1.55f,9);line(8.45f,1,8.45f,9);line(1.55f,5,8.45f,5);break;
        case L'D':
            line(1.67f,1,1.67f,9);
            for(float s:{-1.f,1.f}){
                line(1.67f,5+4*s,5.47f,5+4*s);
                line(5.47f,5+4*s,7.79f,5+2.31f*s);
                line(7.79f,5+2.31f*s,8.42f,5);
            }
            break;
        case L'E':line(1.68f,1,1.68f,9);for(float y:{1.f,5.f,9.f})line(1.68f,y,y==5?7.21f:8.34f,y);break;
        case L'S':
            line(8,2.25f,6.8f,1);line(6.8f,1,3.22f,1);line(3.22f,1,1.8f,2.2f);
            line(1.8f,2.2f,1.8f,3.74f);line(1.8f,3.74f,8.16f,6.2f);
            line(8.16f,6.2f,8.16f,7.72f);line(8.16f,7.72f,6.8f,9);
            line(6.8f,9,3.22f,9);line(3.22f,9,1.86f,7.81f);break;
        case L'B':
            line(1.6f,1,1.6f,9);
            for(float y:{1.f,5.f,9.f})line(1.6f,y,6.8f,y);
            for(float y:{1.f,5.f}){
                line(6.8f,y,8,y+1.11f);line(8,y+1.11f,8,y+2.89f);line(8,y+2.89f,6.8f,y+4);
            }
            break;
        case L'O':ring(5,5,3.47f,4.11f);break;
        case L'C':
            for(int i=0;i<14;i++){
                float a=pi*(.23f+1.54f*i/14),b=pi*(.23f+1.54f*(i+1)/14);
                line(5.23f+3.62f*cosf(a),5+4.1f*sinf(a),5.23f+3.62f*cosf(b),5+4.1f*sinf(b));
            }
            break;
        case L'K':line(1.72f,1,1.72f,9);line(1.72f,6.5f,8,1);line(4.62f,4.09f,8.11f,9);break;
        case L'진':
            jieut(.6f,.88f,5.7f,4.63f);line(8.36f,.33f,8.36f,6.66f);
            line(2,6.58f,2,9.19f);line(2,9.19f,8.81f,9.19f);break;
        case L'입':
            ring(3.29f,2.44f,2.56f,1.98f);line(8.27f,.38f,8.27f,4.68f);
            for(float x:{2.f,8.2f})line(x,5.59f,x,9.39f);
            for(float y:{7.16f,9.39f})line(2,y,8.2f,y);break;
        case L'구':
            line(1.41f,.94f,8.16f,.94f);line(8.16f,.94f,8.16f,5.17f);
            line(.45f,5.76f,9.53f,5.76f);line(5,5.76f,5,9.5f);break;
        case L'하':
            line(2.26f,1.15f,4.02f,1.15f);line(.55f,3.13f,5.9f,3.13f);
            ring(3.25f,6.69f,2.29f,2.48f);vowel(9.6f);break;
        case L'천':
            line(2.1f,.53f,4.17f,.53f);jieut(.74f,2.1f,4.84f,3.35f);
            line(5.74f,3.69f,8.3f,3.69f);line(8.3f,.49f,8.3f,6.69f);
            line(2.2f,6.78f,2.2f,9.28f);line(2.2f,9.28f,8.46f,9.28f);break;
        case L'년':
            line(1,.66f,1,5.31f);line(1,5.31f,6,5.19f);
            for(float y:{1.85f,3.71f})line(5.18f,y,8.21f,y);line(8.21f,.37f,8.21f,6.42f);
            line(2.28f,6.77f,2.28f,9.26f);line(2.28f,9.26f,8.58f,9.26f);break;
        case L'프':
            for(float y:{1.19f,6.52f})line(1.17f,y,8.83f,y);
            for(float x:{3.29f,6.71f})line(x,1.19f,x,6.52f);
            line(.49f,9.09f,9.51f,9.09f);break;
        case L'자':jieut(.74f,1.62f,5.17f,6.58f);vowel(9.56f);break;
        case L'타':
            for(float y:{1.56f,4.82f,8.29f})line(.8f,y,5.28f,y);
            line(.8f,1.56f,.8f,8.29f);vowel(9.5f);break;
        case L'임':
            ring(3.22f,2.44f,2.43f,2.02f);line(8.4f,.45f,8.4f,4.65f);
            for(float x:{2.f,8.21f})line(x,5.91f,x,9.38f);
            for(float y:{5.91f,9.38f})line(2,y,8.21f,y);break;
        case L'테':
            for(float y:{1.55f,4.77f,8.24f})line(.61f,y,3.71f,y);
            line(.61f,1.55f,.61f,8.24f);line(4.34f,4.77f,6.25f,4.77f);
            line(6.25f,.77f,6.25f,9);line(9.08f,.43f,9.08f,9.4f);break;
        case L'라':
            line(.68f,1.47f,5.11f,1.47f);line(5.11f,1.47f,5.11f,4.73f);
            line(.68f,4.73f,5.11f,4.73f);line(.68f,4.73f,.68f,8.21f);
            line(.68f,8.21f,5.43f,8.21f);vowel(9.49f);break;
        case L'스':
            for(float x:{.88f,9.12f})line(5,.91f,x,5.74f);
            line(.43f,8.61f,9.57f,8.61f);break;
        case L'L':line(2,1,2,9);line(2,9,8,9);break;
        case L'A':line(1,9,5,1);line(5,1,9,9);line(3,6,7,6);break;
        case L'T':line(1,1,9,1);line(5,1,5,9);break;
        case L'I':line(3,1,7,1);line(5,1,5,9);line(3,9,7,9);break;
        case L'N':line(2,9,2,1);line(2,1,8,9);line(8,9,8,1);break;
        case L'U':line(2,1,2,7.6f);line(2,7.6f,3.6f,9);line(3.6f,9,6.4f,9);
            line(6.4f,9,8,7.6f);line(8,7.6f,8,1);break;
        case L'M':line(1,9,1,1);line(1,1,5,6);line(5,6,9,1);line(9,1,9,9);break;
        case L'm':
            for(float x:{1.f,5.f,9.f})line(x,4.7f,x,9);
            for(float x:{1.f,5.f}){
                line(x,4.7f,x+1.3f,3.47f);line(x+1.3f,3.47f,x+2.7f,3.47f);
                line(x+2.7f,3.47f,x+4,4.7f);
            }break;
        // Lowercase characters from the mixed-case parking lintel.
        case L'a':ring(4.83f,6.19f,2.54f,2.83f);line(7.39f,3.29f,7.39f,9);break;
        case L'r':line(3.47f,3.33f,3.47f,9);line(3.47f,5.37f,5.18f,3.55f);
            line(5.18f,3.55f,7.1f,3.41f);break;
        case L'k':line(2.38f,.77f,2.38f,9);line(2.51f,6.84f,7.45f,3.31f);
            line(4.53f,5.4f,7.77f,9);break;
        case L'i':line(4.83f,3.42f,4.83f,9);line(4.83f,.98f,4.83f,1.29f);break;
        case L'n':line(2.51f,3.36f,2.51f,9);line(2.51f,4.95f,4.84f,3.41f);
            line(4.84f,3.41f,6.57f,3.57f);line(6.57f,3.57f,7.53f,4.64f);line(7.53f,4.64f,7.53f,9);break;
        case L'g':ring(4.83f,5.94f,2.55f,2.65f);line(7.38f,3.22f,7.38f,9.18f);
            line(7.38f,9.18f,6.12f,10.6f);line(6.12f,10.6f,3.05f,10.32f);break;
        case L'R':line(5,5.5f,8.2f,9);[[fallthrough]];
        case L'P':line(2,9,2,1);line(2,1,7,1);line(7,1,8,2);line(8,2,8,4.5f);line(8,4.5f,7,5.5f);line(7,5.5f,2,5.5f);break;
        case L'G':
            line(8.5f,2.2f,7,1);line(7,1,3,1);line(3,1,1.5f,2.7f);
            line(1.5f,2.7f,1.5f,7.3f);line(1.5f,7.3f,3,9);line(3,9,7,9);
            line(7,9,8.5f,7.6f);line(8.5f,7.6f,8.5f,5.5f);line(8.5f,5.5f,5.5f,5.5f);break;
        }
    }
};
}
