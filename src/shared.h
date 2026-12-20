#define main previousMain
#define draw approved
#include "v06.cpp"
#undef draw
#undef main
constexpr double JOIN=3691005./48000.;
constexpr V MID={800,450};
double ff(double a){return a-floor(a);}
void ellipse(V p,double a,double b,double angle,C c){
 if(a<.08||b<.08)return;
 save();tr(p);turn(angle);scale(a,b);ball({},1,c);pop();
}
void arclet(V p,double a,double b,double angle,double start,double span,double w,C c,double expo=.67){
 if(w<.18||a<.5||b<.4)return;
 auto pos=[&](double x){double q=start+span*x;return V{a*cos(q),b*sin(q)}.rot(angle)+p;};
 swipe(c,pos,w,expo,30+int(abs(span)*15));
}
template<class F> void lens(C c,F pos,double a,double b,double w,double bias=1.,int n=60){
 if(w<.14)return;
 swipe(c,[&](double u){return pos(mix(a,b,u));},w,bias,n);
}
void dust(double t,double amt,double sign=1.){
 for(int i=1;i<=92;i++){
  int j=i*38;
  double u=ff(rnd(j+1)+t*(.038+.056*rnd(j+3))*sign);
  double a=ff(rnd(j)+t*(.043+.106*rnd(j+4)));
  V p{u*1890-145+44*sin(6*a+8*u),1027-1140*a+38*sin(10*u-1.05*t+i)};
  double s=(1.3+5.1*pow(rnd(j+2),3.4))*taper(a,.67)*amt*(.77+.23*cos(3*t+i));
  pearl(p,{sign*.48+.18*cos(i+t),-1},s,1.17+.7*rnd(j+5),i%8==0?bone:i%3?blue:cyan);
 }
}
template<class F>void bank(F f,bool above,int n=230){
 for(int i=0;i<=n;++i){
  double x=-560.+2720.*i/n;
  V p={x,f(x)};
  if(!i)M(p);else L(p);
 }
 double y=above?-1350:1990;L({2160,y});L({-560,y});closep();
}
template<class F,class W>void ribbon(C c,F f,W w,int n=235){
 band(c,[&](double a){double x=2720*a-560;return V{x,f(x)-w(x)};},[&](double a){double x=2720*a-560;return V{x,f(x)+w(x)};},n);
}
struct Camera{
 double z,roll;V at;
 Camera(double t){
  // Ease into the glint, pitch through the meniscus, truck along the keyboard and release.
  const Mark<double> focal[]={{0,1.0},{4.2,1.064},{9.1,1.14},{13.71,1.25},{15.84,1.385},{17.33,1.51},{20,1.015},{25,1.11},{29.3,1.22},{32.2,1.14},{35.9,1.3},{38.7,1.12},{42.6,1.59},{45.22,1.15},{47.71,1.085},{50.4,1.35},{52.48,1.53},{55.25,1.19},{56.396,1.018},{57.59,1.}};
  const Mark<double> tilt[]={{0,0},{13,0},{15.84,-.017},{18.53,-.092},{22.4,-.026},{28.6,.111},{32.8,-.055},{35.9,-.09},{39.72,.101},{42.6,.28},{46.25,-.059},{48.48,-.236},{52.23,.041},{55.73,.148},{56.7,-.032},{57.59,0}};
  const Mark<V> center[]={{0,{799,450}},{4.2,{851,460}},{10.13,{761,431}},{15.84,{851,493}},{18.,{814,490}},{20.,{752,402}},{24.11,{805,423}},{29.8,{859,504}},{33.3,{747,495}},{35.91,{792,419}},{38.7,{866,444}},{42.6,{718,474}},{45.82,{814,410}},{48.19,{914,431}},{51.7,{765,453}},{55.98,{819,448}},{57.59,{800,450}}};
  at=track(t,center);z=track(t,focal);roll=track(t,tilt);
 }
 void use(){tr(MID);turn(roll);sc(z);tr(at*(-1.));}
};
