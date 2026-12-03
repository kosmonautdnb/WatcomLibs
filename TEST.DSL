float ret = 0;
int seed = 12345678i;

#define noise2d(__x__, __y__) {\
  int x = (int)(__x__)^seed; int y = (int)(__y__)^seed;\
  unsigned int k = x * 374761393i + y * 668265263i; k = (k ^ (k>>13i)) * 1274126177i; k = k ^ (k >>16i);\
  ret = (float)(k & 65535i)/(float)65535.0;\
}

#define fNoise(__x__,__y__) {\
  float x = (float)(__x__); float y = (float)(__y__);\
  int xi = (int)floor(x); int yi = (int)floor(y);\
  float xf = frac(x); float yf = frac(y);\
  noise2d(xi,yi); float knn = ret;\
  noise2d(xi+1i,yi); float kpn = ret;\
  noise2d(xi+1i,yi+1i); float kpp = ret;\
  noise2d(xi,yi+1i); float knp = ret;\
  float up = (kpn - knn)*xf + knn;\
  float down = (kpp - knp)*xf + knp;\
  ret = (down - up)*yf + up;\
}

for(int channel = 0; channel < 3; channel++) {
float sx = coords.x;
float sy = coords.y;
sx = sx * 2 - 1;
sy = sy * 2 - 1;
sx *= dimensions.x / dimensions.y * 16.0/9.0;
float ang = atan2(sx,sy);
float dist = sqrt(sx*sx+sy*sy);
dist = 1.0/(0.1+dist);
ang += sin(dist*3+channel*0.2)*PI*0.2+dist*0.5;
dist += channel * 0.05;
float shade = 1-pow(dist,1.2)*0.125;
int checker = (((int)(dist*2.0)+(int)((ang+PI)*12/(2*PI))) & 1i);
shade -= checker*0.4;
if (shade > 1) shade = 1;
if (shade < 0) shade = 0;
sx = sin(ang) * dist;
sy = cos(ang) * dist;
seed = 12345678i+checker*123456;
float scal = 10.0;
float ampl = 0.5;
float l = 0;
for (int i = 0i; i < 8i; i++) {
  fNoise(sx*scal,sy*scal);
  l += ret * ampl;
  ampl *= 0.5;
  scal *= 2.0;
  seed += 12345123i;
}
l *= sin((coords.y+coords.x)*dimensions.y/4.0)*0.2+0.8;
l *= shade;
l *= 2.0; l = pow(l,2.2);
l = 1 - l*3;
switch(channel) {
case 0i: fragment.r = l; break;
case 1i: fragment.g = l; break;
case 2i: fragment.b = l; break;
}
}