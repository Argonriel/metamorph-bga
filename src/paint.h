// Local transparency for looking through the front film into the rear water.
extern "C" {
 void cairo_push_group(Context*);
 void cairo_pop_group_to_source(Context*);
 void cairo_paint_with_alpha(Context*,double);
 void cairo_set_operator(Context*,int);
}
void layer(){cairo_push_group(g);}
void composite(double a=1.){cairo_pop_group_to_source(g);cairo_paint_with_alpha(g,sat(a));}
void carve(bool cut){cairo_set_operator(g,cut?0:2);}
double taper(double u,double p=.8){return pow(max(0.,sin(pi*sat(u))),p);}
C tint(C a,C b,double u){
 C out=0;
 for(int j=0;j<24;j+=8)out|=int(.5+mix(double((a>>j)&255),double((b>>j)&255),sat(u)))<<j;
 return out;
}
template<class F>void orbitPath(F pos,int n){
 M(pos(0.));for(int i=1;i<n;i++)L(pos(tau*i/n));closep();
}
template<class F>void loop(C c,F pos,int n=70){orbitPath(pos,n);fill(c);}
template<class T> T spline(T a,T b,T c,T d,double u,double a0,double a1){
 return mix(b,c,sm(u))+((c-a)*(a0*(1.-u))-(d-b)*(a1*u))*(u*(1-u));
}
template<class T> struct Mark{double time;T p;};
template<class T,size_t N>T track(double t,const Mark<T>(&points)[N]){
 if(t<=points[0].time)return points[0].p;
 if(t>=points[N-1].time)return points[N-1].p;
 int i=0;while(i<N-2&&t>points[i+1].time)i++;
 auto &a=points[max(0,i-1)],&b=points[i],&c=points[i+1],&d=points[min((int)N-1,i+2)];
 double dt=c.time-b.time;
 return spline(a.p,b.p,c.p,d.p,(t-b.time)/dt,dt/(c.time-a.time),dt/(d.time-b.time));
}
