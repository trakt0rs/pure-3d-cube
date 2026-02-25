#pragma once

#include <cmath>

#include "vec3.h"

struct mat4
{
    float m[16];

    mat4()
    {
        m[0] = 1.0f; m[4] = 0.0f; m[8]  = 0.0f; m[12] = 0.0f;
        m[1] = 0.0f; m[5] = 1.0f; m[9]  = 0.0f; m[13] = 0.0f;
        m[2] = 0.0f; m[6] = 0.0f; m[10] = 1.0f; m[14] = 0.0f;
        m[3] = 0.0f; m[7] = 0.0f; m[11] = 0.0f; m[15] = 1.0f;
    }

    static mat4 identity()
    {
        return mat4();
    }

    static mat4 rotation(const vec3& rotation)
    {
        float cx = cosf(rotation.x), sx = sinf(rotation.x);
        float cy = cosf(rotation.y), sy = sinf(rotation.y);
        float cz = cosf(rotation.z), sz = sinf(rotation.z);
        
        mat4 result;
        result.m[0] = cy * cz;
        result.m[1] = cy * sz;
        result.m[2] = -sy;
        result.m[3] = 0.0f;
        
        result.m[4] = sx * sy * cz - cx * sz;
        result.m[5] = sx * sy * sz + cx * cz;
        result.m[6] = sx * cy;
        result.m[7] = 0.0f;
        
        result.m[8]  = cx * sy * cz + sx * sz;
        result.m[9]  = cx * sy * sz - sx * cz;
        result.m[10] = cx * cy;
        result.m[11] = 0.0f;
        
        result.m[12] = 0.0f;
        result.m[13] = 0.0f;
        result.m[14] = 0.0f;
        result.m[15] = 1.0f;

        return result;
    }
 
    static mat4 translation(const vec3& translation) 
    {
        mat4 result;
        result.m[12] = translation.x;
        result.m[13] = translation.y;
        result.m[14] = translation.z;
        return result;
    }

    static mat4 transform(const vec3& translate, const vec3& rotation, const vec3& scale)
    {
        mat4 result;
        float cx = cosf(rotation.x); float sx = sinf(rotation.x);
        float cy = cosf(rotation.y); float sy = sinf(rotation.y);
        float cz = cosf(rotation.z); float sz = sinf(rotation.z);
        
        result.m[0]  = scale.x * (cy * cz);
        result.m[1]  = scale.x * (cy * sz);
        result.m[2]  = scale.x * (-sy);
        result.m[3]  = 0.0f;
        
        result.m[4]  = scale.y * (sx * sy * cz - cx * sz);
        result.m[5]  = scale.y * (sx * sy * sz + cx * cz);
        result.m[6]  = scale.y * (sx * cy);
        result.m[7]  = 0.0f;
        
        result.m[8]  = scale.z * (cx * sy * cz + sx * sz); 
        result.m[9]  = scale.z * (cx * sy * sz - sx * cz);
        result.m[10] = scale.z * (cx * cy);
        result.m[11] = 0.0f;
        
        result.m[12] = translate.x;
        result.m[13] = translate.y;
        result.m[14] = translate.z;
        result.m[15] = 1.0f;
        
        return result;
    }

    mat4 operator*(const mat4& other) const
    {
        mat4 result;
        for(int i = 0; i < 4; i++) {
            for(int j = 0; j < 4; j++) {
                result.m[i * 4 + j] = 0;
                for(int k = 0; k < 4; k++) {
                    result.m[i * 4 + j] += m[k * 4 + j] * other.m[i * 4 + k];
                }
            }
        }
        return result;
    }

    vec3 operator*(const vec3& v) const
    {
        float w = m[3] * v.x + m[7] * v.y + m[11] * v.z + m[15];
        return {
            (m[0] * v.x + m[4] * v.y + m[8]  * v.z + m[12]) / w,
            (m[1] * v.x + m[5] * v.y + m[9]  * v.z + m[13]) / w,
            (m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]) / w
        };
    }
};