namespace Delivery {
constexpr int width=3840,height=2160,N=width*height;
// BT.709 studio range, centered chroma sampled over each 2x2 cell.
void convert(const uint32_t* __restrict p,unsigned char* __restrict dst){
   for(int j=0;j<height;j+=2){
      int row=j*width, c=row/4;
      const uint32_t *s0=p+row,*s1=s0+width;
      unsigned char* y0=dst+row,*y1=y0+width,*u=dst+N+c,*v=u+N/4;
      #pragma omp simd
      for(int i=0;i<width/2;i++){
        auto lum=[](uint32_t v){return (16*65536+32768+11966*((v>>16)&255)+40254*((v>>8)&255)+4064*(v&255))>>16;};
        uint32_t a=s0[i*2],b=s0[i*2+1],d=s1[i*2],e=s1[i*2+1];
        y0[2*i]=lum(a);y0[2*i+1]=lum(b);
        y1[2*i]=lum(d);y1[2*i+1]=lum(e);
        int rb=(a&0xff00ff)+(b&0xff00ff)+(d&0xff00ff)+(e&0xff00ff);
        int r=rb>>16,g=((a&0xff00)+(b&0xff00)+(d&0xff00)+(e&0xff00))>>8,bl=rb&1023;
        u[i]=(128*262144+131072-6596*r-22189*g+28785*bl)>>18;
        v[i]=(128*262144+131072+28785*r-26145*g-2640*bl)>>18;
      }
   }
}
}
int main(int argc,char**argv){
 if(argc!=3)return 1;
 version=2;
 int start=atoi(argv[1]),end=atoi(argv[2]);
 #pragma omp parallel num_threads(4)
 {
   Frame f(3840);
   vector<unsigned char> dst(Delivery::N*3/2);
   #pragma omp for schedule(dynamic,1) ordered
   for(int i=start;i<end;i++){
     save();cairo_new_path(g);
     sequence(i/120.,false);pop();cairo_surface_flush(f.surf);
     Delivery::convert(f.a.data(),dst.data());
     #pragma omp ordered
     {if(fwrite(dst.data(),1,dst.size(),stdout)!=dst.size())exit(3);}
   }
 }
}
