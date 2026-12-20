#include "garden.h"
#include "medusa.h"
namespace Bio {
// The dark sheet coming up over the meadow has a scalloped, travelling lip.
// All the accents are anchored to the same fold as the aperture.
void crest(double t){
 double a=S(152.79,153.61,t);if(a<=0)return;
 auto lip=[&](double x){
   double q=x-868.;
   return 1301.-2023.*a+186*sin(.0035*q+t*4.18)+148*cos(.0057*q-4.3*t)+63*sin(.012*q+t*5.6)
       -227*G(q,406-1102*a,121);
 };
 bank(lip,false,424);fill(ink);
 for(int j=0;j<8;j++){
   auto f=[&](double x){return lip(x)+14+52*j+12*cos(x*.012+6.22*t-j*.72);};
   ribbon(j%2?blue:cyan,f,[&](double x){return(21.+j*3)*(.55+.43*sin(x*.007-t*7.23+2.38*j));},320);
   for(int h=0;h<4;h++){
     double k=h+j*4;double x=ff(.416*a+rnd(k+131))*2610-526,r=122+216*rnd(k+717);
     lens(h==1?bone:j%2==0?blue:ink,[&](double x){return V{x,f(x)+13*sin(.011*x+4.5*t+h)};},x-r,x+r,5.68,.71,88);
   }
 }
 for(int i=0;i<98;i++){
   double x=rnd(i+837)*1941-120+(a-.5)*(121*rnd(816+i)-65.);
   double u=S(152.78+rnd(231+i)*.29,153.61,t);
   V p={x,lip(x)-(291*rnd(133+i)+14.)*taper(u)};
   V v={.32*cos(t*6+i),-1.};
   pearl(p,v,(2.+11*sq(rnd(8*i+1)))*taper(u),1.32+2.5*rnd(i*43+21),i%4?i%2?ink:blue:cyan);
 }
}
}
void alive(double t){
 if(t<153.6){
    Garden::draw(t);Bio::crest(t);seed(Garden::core(t),17.);
 }else{
    Medusa::draw(t);seed(Medusa::core(t),17.+2.35*Medusa::pulse(t-153.6)*S(153.6,154.6,t));
 }
}
