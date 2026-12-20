#include "cuts.h"
struct Frame{
 int w,h;vector<uint32_t> a; Surface *surf;
 Frame(int W):w(W),h(W*9/16),a(w*h){surf=cairo_image_surface_create_for_data((unsigned char*)a.data(),1,w,h,w*4);g=cairo_create(surf);sc(w/1600.);cairo_set_tolerance(g,.19);}
 ~Frame(){cairo_destroy(g);cairo_surface_destroy(surf);}
 void expose(double t){draw(t);cairo_surface_flush(surf);}
};
int main(int argc,char**argv){
 if(argc<3)return 1;
 int W=atoi(argv[1]);
 if(strcmp(argv[2],"render")!=0){
  for(int i=2;i<argc;i++){
   Frame f(W);f.expose(atof(argv[i]));string name="work/t"+string(argv[i])+".png";cairo_surface_write_to_png(f.surf,name.c_str());
  }
 }else{
  int start=atoi(argv[3]),end=atoi(argv[4]);double rate=atof(argv[5]);
  #pragma omp parallel for schedule(dynamic,1) ordered num_threads(6)
  for(int i=start;i<end;i++){Frame f(W);f.expose(i/rate);
  #pragma omp ordered
  {fwrite(f.a.data(),4,f.a.size(),stdout);if((i-start)%60==0)fprintf(stderr,"frame %d\n",i);}
  }
 }
 return 0;
}
