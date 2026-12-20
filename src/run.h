int main(int argc,char** argv){
 if(argc<4)return 1;
 int w=atoi(argv[1]);bool b=false;if(argv[2][0]>=49&&argv[2][0]<=52)version=argv[2][0]-48;
 if(!strcmp(argv[3],"render")){
  if(argc<6)return 1;
  double rate=(argc>6?atof(argv[6]):60.); if(rate<=0)return 2;
  int start=atoi(argv[4]),end=atoi(argv[5]);
  #pragma omp parallel for schedule(dynamic,1) ordered num_threads(5)
  for(int i=start;i<end;i++){
   Frame f(w);sequence(i/rate,b);cairo_surface_flush(f.surf);
   #pragma omp ordered
   {fwrite(f.a.data(),4,f.a.size(),stdout);if(i%300==0)fprintf(stderr,"%d\n",i);}
  }
 }else for(int i=3;i<argc;i++){
  Frame f(w);sequence(atof(argv[i]),b);cairo_surface_flush(f.surf);
  string name=string("work/")+argv[2]+argv[i]+".png";
  cairo_surface_write_to_png(f.surf,name.c_str());
 }
}
