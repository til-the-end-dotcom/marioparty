// Maths library: projection matrices (HuGuPerspectiveVF).

#include "common.h"
#include "hu_geo.h"

void sincosdf(f32, f32*, f32*);

// HuGuPerspectiveF with the arguments in a structure.
void HuGuPerspectiveVF(Matrix4f m, u16* perspNorm, HuGuPerspectiveParam* p) {
    f32 cot;
    f32 zScale;
    f32 nearFar;
    f32 s;
    f32 c;

    sincosdf(p->fovy * 0.5f, &s, &c);
    cot = (c / s) * p->scale;
    zScale = p->scale / (p->near - p->far);
    nearFar = p->near + p->far;
    
    m[0][0] = cot / p->aspect;
    m[1][1] = cot;
    m[2][2] = nearFar * zScale;
    m[2][3] = -p->scale;
    m[3][2]= (p->near + p->near) * p->far * zScale;
    m[0][1] = m[0][2] = m[0][3] = m[1][0] = m[1][2] =
    m[1][3] = m[2][0] = m[2][1] = m[3][0] = m[3][1] = m[3][3] = 0.0f;
    
    if (perspNorm != NULL) {
        if (nearFar <= 2.0f) {
            *perspNorm = -1;
            return;
        }
        
        *perspNorm = 131072.0f / nearFar;
        
        if (*perspNorm == 0) {
            *perspNorm = 1;
        }
    }
}