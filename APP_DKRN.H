#ifndef __APP_DKRN_HPP__
#define __APP_DKRN_HPP__

#define PI R(31415927,10000000)

typedef volatile float (*func1)(volatile float x);
typedef volatile float (*func2)(volatile float x, volatile float y);
typedef volatile float (*func2i)(volatile int x, volatile int y);
typedef volatile float (*func3)(volatile float x, volatile float y, volatile float z);

#define DLSL_MAXTEX 8

#pragma pack(push)
#pragma pack(1)

class DLSL_VEC4 {
public:
  DLSL_VEC4() {x = y = z = w = 0;}
  DLSL_VEC4(float _x, float _y, float _z = 0, float _w = 0) {x = _x; y = _y; z = _z; w = _w;}
  union {
    float x,r;
  };
  union {
    float y,g;
  };
  union {
    float z,b;
  };
  union {
    float w,a;
  };

  DLSL_VEC4 &operator+=(const DLSL_VEC4 &b) {x += b.x; y += b.y; z += b.z; w += b.w; return *this;}
  DLSL_VEC4 &operator-=(const DLSL_VEC4 &b) {x -= b.x; y -= b.y; z -= b.z; w -= b.w; return *this;}
  DLSL_VEC4 &operator*=(const DLSL_VEC4 &b) {x *= b.x; y *= b.y; z *= b.z; w *= b.w; return *this;}
  DLSL_VEC4 &operator/=(const DLSL_VEC4 &b) {x /= b.x; y /= b.y; z /= b.z; w /= b.w; return *this;}

  DLSL_VEC4 &operator+=(const float b) {x += b; y += b; z += b; w += b; return *this;}
  DLSL_VEC4 &operator-=(const float b) {x -= b; y -= b; z -= b; w -= b; return *this;}
  DLSL_VEC4 &operator*=(const float b) {x *= b; y *= b; z *= b; w *= b; return *this;}
  DLSL_VEC4 &operator/=(const float b) {x /= b; y /= b; z /= b; w /= b; return *this;}

  DLSL_VEC4 xx() const {return DLSL_VEC4(x,x);}
  DLSL_VEC4 xy() const {return DLSL_VEC4(x,y);}
  DLSL_VEC4 xz() const {return DLSL_VEC4(x,z);}
  DLSL_VEC4 yx() const {return DLSL_VEC4(y,x);}
  DLSL_VEC4 yy() const {return DLSL_VEC4(y,y);}
  DLSL_VEC4 yz() const {return DLSL_VEC4(y,z);}
  DLSL_VEC4 zx() const {return DLSL_VEC4(z,x);}
  DLSL_VEC4 zy() const {return DLSL_VEC4(z,y);}
  DLSL_VEC4 zz() const {return DLSL_VEC4(z,z);}
  DLSL_VEC4 xxx() const {return DLSL_VEC4(x,x,x);}
  DLSL_VEC4 xxy() const {return DLSL_VEC4(x,x,y);}
  DLSL_VEC4 xxz() const {return DLSL_VEC4(x,x,z);}
  DLSL_VEC4 xyx() const {return DLSL_VEC4(x,y,x);}
  DLSL_VEC4 xyy() const {return DLSL_VEC4(x,y,y);}
  DLSL_VEC4 xyz() const {return DLSL_VEC4(x,y,z);}
  DLSL_VEC4 xzx() const {return DLSL_VEC4(x,z,x);}
  DLSL_VEC4 xzy() const {return DLSL_VEC4(x,z,y);}
  DLSL_VEC4 xzz() const {return DLSL_VEC4(x,z,z);}
  DLSL_VEC4 yxx() const {return DLSL_VEC4(y,x,x);}
  DLSL_VEC4 yxy() const {return DLSL_VEC4(y,x,y);}
  DLSL_VEC4 yxz() const {return DLSL_VEC4(y,x,z);}
  DLSL_VEC4 yyx() const {return DLSL_VEC4(y,y,x);}
  DLSL_VEC4 yyy() const {return DLSL_VEC4(y,y,y);}
  DLSL_VEC4 yyz() const {return DLSL_VEC4(y,y,z);}
  DLSL_VEC4 yzx() const {return DLSL_VEC4(y,z,x);}
  DLSL_VEC4 yzy() const {return DLSL_VEC4(y,z,y);}
  DLSL_VEC4 yzz() const {return DLSL_VEC4(y,z,z);}
  DLSL_VEC4 zxx() const {return DLSL_VEC4(z,x,x);}
  DLSL_VEC4 zxy() const {return DLSL_VEC4(z,x,y);}
  DLSL_VEC4 zxz() const {return DLSL_VEC4(z,x,z);}
  DLSL_VEC4 zyx() const {return DLSL_VEC4(z,y,x);}
  DLSL_VEC4 zyy() const {return DLSL_VEC4(z,y,y);}
  DLSL_VEC4 zyz() const {return DLSL_VEC4(z,y,z);}
  DLSL_VEC4 zzx() const {return DLSL_VEC4(z,z,x);}
  DLSL_VEC4 zzy() const {return DLSL_VEC4(z,z,y);}
  DLSL_VEC4 zzz() const {return DLSL_VEC4(z,z,z);}
};

DLSL_VEC4 operator+(const DLSL_VEC4 &a, const DLSL_VEC4 &b) {DLSL_VEC4 r; r.x = a.x + b.x;  r.y = a.y + b.y;  r.z = a.z + b.z; r.w = a.w + b.w; return r;}
DLSL_VEC4 operator-(const DLSL_VEC4 &a, const DLSL_VEC4 &b) {DLSL_VEC4 r; r.x = a.x - b.x;  r.y = a.y - b.y;  r.z = a.z - b.z; r.w = a.w - b.w; return r;}
DLSL_VEC4 operator*(const DLSL_VEC4 &a, const DLSL_VEC4 &b) {DLSL_VEC4 r; r.x = a.x * b.x;  r.y = a.y * b.y;  r.z = a.z * b.z; r.w = a.w * b.w; return r;}
DLSL_VEC4 operator/(const DLSL_VEC4 &a, const DLSL_VEC4 &b) {DLSL_VEC4 r; r.x = a.x / b.x;  r.y = a.y / b.y;  r.z = a.z / b.z; r.w = a.w / b.w; return r;}

DLSL_VEC4 operator+(const DLSL_VEC4 &a, const float b) {DLSL_VEC4 r; r.x = a.x + b;  r.y = a.y + b;  r.z = a.z + b; r.w = a.w + b; return r;}
DLSL_VEC4 operator-(const DLSL_VEC4 &a, const float b) {DLSL_VEC4 r; r.x = a.x - b;  r.y = a.y - b;  r.z = a.z - b; r.w = a.w - b; return r;}
DLSL_VEC4 operator+(const float a, const DLSL_VEC4 &b) {DLSL_VEC4 r; r.x = a + b.x;  r.y = a + b.y;  r.z = a + b.z; r.w = a + b.w; return r;}
DLSL_VEC4 operator-(const float a, const DLSL_VEC4 &b) {DLSL_VEC4 r; r.x = a - b.x;  r.y = a - b.y;  r.z = a - b.z; r.w = a - b.w; return r;}

DLSL_VEC4 operator*(const DLSL_VEC4 &a, const float b) {DLSL_VEC4 r; r.x = a.x * b;  r.y = a.y * b;  r.z = a.z * b; r.w = a.w * b; return r;}
DLSL_VEC4 operator/(const DLSL_VEC4 &a, const float b) {DLSL_VEC4 r; r.x = a.x / b;  r.y = a.y / b;  r.z = a.z / b; r.w = a.w / b; return r;}
DLSL_VEC4 operator*(const float a, const DLSL_VEC4 &b) {DLSL_VEC4 r; r.x = a * b.x;  r.y = a * b.y;  r.z = a * b.z; r.w = a * b.w; return r;}
DLSL_VEC4 operator/(const float a, const DLSL_VEC4 &b) {DLSL_VEC4 r; r.x = a / b.x;  r.y = a / b.y;  r.z = a / b.z; r.w = a / b.w; return r;}

float dot(const DLSL_VEC4 &a, const DLSL_VEC4 &b) {return a.x*b.x + a.y*b.y + a.z*b.z;}
DLSL_VEC4 cross(const DLSL_VEC4 &a, const DLSL_VEC4 &b) {DLSL_VEC4 r; r.x = a.y*b.z - a.z*b.y; r.y = a.z*b.x - a.x*b.z; r.z = a.x*b.y - a.y*b.x; return r;}

class DLSL_TEX {
public:
  int w,h;
  unsigned int *data;
};

class DLSL_BAG {
public:
  DLSL_VEC4 inputScreenCoordinate; 
  DLSL_VEC4 inputScreenDimensions; 
  float timeInSeconds;
  DLSL_TEX textures[DLSL_MAXTEX];
  DLSL_VEC4 outputColor;  
  func1 __frac;
  func1 __trunc;
  func1 __round;
  func1 __ceil;
  func1 __floor;
  func1 __sin;
  func1 __cos;
  func1 __abs;
  func1 __sqrt;
  func1 __atan;
  func1 __saturate;
  func1 __log;
  func2 __mod;
  func2 __max;
  func2 __min;
  func2 __atan2;
  func2 __pow;
  func2i __R;
  func3 __clamp;
  func3 __mix;
  func3 __lerp;
};

#ifdef __SHADERON__
#define float2 DLSL_VEC4
#define float3 DLSL_VEC4
#define float4 DLSL_VEC4
#define vec2 DLSL_VEC4
#define vec3 DLSL_VEC4
#define vec4 DLSL_VEC4
#define frac(__a__) bag->__frac(__a__)
#define trunc(__a__) bag->__trunc(__a__)
#define round(__a__) bag->__round(__a__)
#define ceil(__a__) bag->__ceil(__a__)
#define floor(__a__) bag->__floor(__a__)
#define sin(__a__) bag->__sin(__a__)
#define cos(__a__) bag->__cos(__a__)
#define abs(__a__) bag->__abs(__a__)
#define sqrt(__a__) bag->__sqrt(__a__)
#define atan(__a__) bag->__atan(__a__)
#define saturate(__a__) bag->__saturate(__a__)
#define log(__a__) bag->__log(__a__)
#define mod(__a__,__b__) bag->__mod(__a__,__b__)
#define max(__a__,__b__) bag->__max(__a__,__b__)
#define min(__a__,__b__) bag->__min(__a__,__b__)
#define atan2(__a__,__b__) bag->__atan2(__a__,__b__)
#define pow(__a__,__b__) bag->__pow(__a__,__b__)
#define R(__a__,__b__) bag->__R(__a__,__b__)
#define clamp(__a__,__b__,__c__) bag->__clamp(__a__,__b__,__c__)
#define mix(__a__,__b__,__c__) bag->__mix(__a__,__b__,__c__)
#define lerp(__a__,__b__,__c__) bag->__lerp(__a__,__b__,__c__)
#endif // __SHADERON__

#pragma pack(pop)

#endif //__APP_DKRN_HPP__
