 // Final curl. The wave coordinate u turns into the drop's angle 2*pi*u.
 // The six strips share its surface through the handoff to water.h.
 struct Tension {
   double t,z,seal,bind,scaleX,scaleY,neck,head,pull,phase,twirl;
   V middle;
   Tension(double t,V p):t(t){
     seal=S(73.33,75.93,t);
     bind=S(73.55,75.62,t);
     z=(t-JOIN)*S(JOIN-.238,JOIN-.047,t);
     pull=G(t,76.178,.103);
     static const Mark<double> radius[]={{73.0,319.},{73.8,313.},{74.39,349.},{74.95,295.},
       {75.35,307.},{75.84,228.},{76.195,119.},{76.41,147.},{76.61,133.},{76.87,139.}};
     static const Mark<double> direction[]={{73.,-.4},{73.6,-.51},{74.36,-.12},{74.94,.26},{75.46,.54},
       {75.91,.23},{76.19,-.04},{76.48,.04},{76.85,0.}};
     double r=track(t,radius)+14*sin(z*4.6);
     head=track(t,direction)-.06*sin(7*z);
     double rebound=.14*G(t,76.396,.09);
     double squash=1.+.055*sin(tau*z*2.3)-.24*pull+rebound+.057*sin((t-73.1)*5.83)*S(76.38,75.694,t);
     scaleX=r*squash;scaleY=r/sqrt(squash);
     phase=(t-76.48)*S(76.46,75.895,t)+z;
     twirl=-.322*sin((t-73.66)*2.67)*S(76.26,75.563,t);
     neck=(.56+.23*cos(11*phase))*(.03+.97*S(74.28,76.19,t))+.065*pull;
     middle=mix(p,V{783.,483.-29*cos(z*4.)},S(74.79,76.7,t))
            +V{-23.*G(t,75.74,.39),28.*pull-39.*G(t,75.17,.69)-22.*G(t,76.38,.142)};
   }
   V edge(double u,double depth)const{
     double a=1+.049*sin(3*u-7*phase)+.025*sin(5*u+6*phase)+.025*sin(2*u-5*phase);
     double q=cos(u);
     V face={sin(u)*(a-depth)*(1.-.07*q)-neck*pow(max(0.,q),21)*.084,
             (depth-a)*q-neck*pow(max(0.,q),38)};
     return middle+V{face.x*scaleX,face.y*scaleY}.rot(head);
   }
   void settle(const Sounding& body)const{
     if(t<=73.33)return;
     auto shell=[&](C pigment,double a,double b,double dep,double width,double bias){
        auto edgeAt=[&](double v,double side){
           double q=mix(a,b,v)+.05*sin(z*8+v*pi);
           double u=q/tau;
           double w=width*pow(max(0.,sin(pi*pow(v,bias))),.8);
           double strain=seal*(1.+.11*pull);
           double dist=dep+w*side*strain;
           V from=body.P(u,.50)-body.Nrm(u)*((dist-.084)*scaleY);
           V to=edge(q+twirl*bind,dist);
           return mix(from,to,bind);
        };
        band(pigment,[&](double v){return edgeAt(v,-.17);},[&](double v){return edgeAt(v,.83);},135);
     };
     double spin=.19*sin(5*z);
     shell(cyan,.08+spin*1.22,2.41+spin*.77,.0,.13,.57);
     shell(blue,1.67+spin*.85,4.2+spin,.032,.35,1.8);
     shell(cyan,2.67+spin,6.27+spin*.82,.01,.215,.51);
     shell(bone,4.41+spin,5.92+spin,.235,.087,.69);
     shell(bone,1.84+spin*1.2,2.84+spin,.15,.083,1.65);
     shell(blue,.9+spin,1.57+spin,.18,.12,.62);
     // Fine threads at the two ends pinch off into the beads in the next shot.
     V crown=edge(0,0.);
     for(int j=0;j<4;j++){
       double u=z*1.32+.16*j;
       double s=S(.65-j*.14,.36-j*.14,z);
       double e=S(75.07+.143*j,76.15+.026*j,t);
       double f=S(75.41+.18*j,76.44+.105*j,t);
       V origin=body.P(j%2?.996:.004,.5);
       V pos=crown+V{(17+22*j)*sin(u*4)*s,-10-(61+38*j)*s};
       V b=mix(origin,pos,f)+V{(j%2?-1.:1.)*(22.+26*j)*taper(f),-51*taper(f)};
       if(f<.575&&f>.0){
         auto line=[&](double k){return mix(origin,b,k)+V{(20.-14*j)*taper(k),14*taper(k)};};
         lens(j%2?blue:cyan,line,.0,1.,(3.3-.64*j)*taper(f)*S(.575,.275,f),1.2,42);
       }
       pearl(b,{.12,-1},(17-j*3)*S(.78-.14*j,.61-.14*j,z)*e,1.05+(1.-s)*3,j==2?blue:cyan);
     }
   }
 };
