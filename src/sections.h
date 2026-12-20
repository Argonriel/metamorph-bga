 // Each orbit begins as a pair of coincident paths on the travelling wave.
 // A single 2D projection supplies both the visible pigments and the red body's bearing.
 double system()const{return S(60.98,63.04,t)*S(68.99,67.02,t);}
 double phaseRed()const{
   static const Mark<double> phaseKeys[]={
     {59.68,-.53},{60.8,1.59},{61.21,2.67},{61.57,3.42},
     {62.43,4.19},{63.31,5.94},{64.28,7.23},{65.18,8.82},
     {66.11,9.8},{66.56,10.59},{67.17,11.94},{67.56,12.5},
     {68.04,12.96},{68.58,13.76},{69.43,14.72}};
   return track(t,phaseKeys);
 }
 struct Ecliptic {
   const Sounding& own;
   int k,j;
   double d,z,b,press,tilt,longR,shortR,gate,ring,sweep,pulse;
   V hub,pc,axis,normal;
   Ecliptic(const Sounding& o,int id):own(o),k(id),j(k-2){
     double t=o.t,e=o.extent(),h=o.system();
     d=t-62.43;z=j/2.;b=1.93*d-.68*j;press=0;
     static const Mark<double> pitch[]={{59.76,0},{60.95,-.12},{61.21,-.21},{62.43,-.34},{63.84,-.19},{65.44,.37},{66.56,.07},{67.17,-.33},{68.44,-.46},{69.89,0}};
     static const Mark<double> aperture[]={{59.7,0},{61.21,135},{61.85,103},{62.43,180},{63.3,113},{64.9,53},{65.44,19},{66.56,-165},{67.17,-224},{67.86,-141},{69.9,-40}};
     static const Mark<double> spacing[]={{59.7,0},{61.21,61},{62.43,87},{63.33,106},{64.61,82},{65.61,103},{66.56,74},{67.17,44},{67.96,32},{69.9,0}};
     double turn=track(t,pitch),sep=track(t,spacing),ap=track(t,aperture);
     double fan=.48*G(t,65.21,1.01)-.229*G(t,67.46,.86);
     double scatter=.65*G(t,64.91,1.23);
     double wave=o.call(61.21)+o.call(62.43)+o.call(66.56)+.7*o.call(67.17);
     hub={800+76*cos(1.19*d),416-34*sin(1.17*d)-24*wave};
     for(double hit:{61.21,62.43,66.56,67.17})press+=G(t,hit+.082*(hit<65?j:-j),.186);
     gate=S(59.71+.167*k,61.99+.103*k,t)*S(69.92-.133*k,67.43-.087*k,t);
     sweep=-.5*pi+.77*d+.61*j+.82*sin(.89*d+.4*j);
     tilt=turn+z*fan+.048*sin(b*.76);
     longR=556.-141*z*z+41*sin(b*1.17)+56*press+73*scatter;
     shortR=ap+14*sin(b+.21)+z*24*cos(2.2*d)+15*press;
     pc=hub+V{204.*z*sin(1.19*d-.46)+32*cos(b*.97),sep*j+15*sin(2*b)-37*G(t,65.32,.52)}.rot(turn);
     if(h>0){
       // The old stacked sections shear into a single moving plane with a shared focus.
       double rake=.327*sin(1.165*d-1.84)-.151*cos(.96*d);
       double proj=.40+.18*sin(d*1.61-.41)+.066*wave;
       double scale=1.+.14*cos(1.62*d+.44)+.067*wave;
       double orbit=scale*(451.+123.*j+16.*j*j);
       hub=hub+V{85.*sin(1.61*d+.1),28.*cos(1.83*d-.43)}*h;
       pc=mix(pc,hub+V{-7.8*j*j,6.3*j}.rot(rake),h);
       tilt=mix(tilt,rake+.066*j*sin(d+.8)+.148*z*cos(1.29*d-.8),h);
       longR=mix(longR,orbit,h);
       shortR=mix(shortR,orbit*(proj+.045*cos(d+j))*(1.-.073*j),h);
     }
     axis=unit(tilt);normal=axis.perp();
     ring=gate*e;
     pulse=(k%2==0?(k==2?1.06:.69):.185)*(.69+.19*sin(b*.84)+.27*press);
     pulse*=1.-h*(j==0?.31:.12);
   }
   V operator()(double q)const{
     double cs=cos(q),sn=sin(q);
     V target=pc+axis*(longR*cs+5*cos(2*q+2.3*d+j*.28))+normal*(shortR*sn+4*cos(q*3-d*2.14+.3*j)+2.8*sin(4.*q+b*1.531));
     if(gate==1.)return target;
     return mix(own.P(.5-.495*cs,.5),target,gate);
   }
 };
 double pathLock()const{return S(60.59,61.935,t)*S(69.74,68.38,t);}
 V pilot(V a)const{
   if(mode!=2||pathLock()<=0.)return a;
   return mix(a,Ecliptic(*this,2)(phaseRed()),pathLock());
 }
 void sections()const{
   double d=t-62.43,h=system(),H=pathLock();
   Ecliptic guide(*this,2);
   for(int k=0;k<5;k++){
     Ecliptic curve(*this,k);int j=curve.j;
     double pulse=curve.pulse,b=curve.b,ring=curve.ring,shortR=curve.shortR,longR=curve.longR;
     V normal=curve.normal;
     auto inkline=[&](C col,double from,double len,double width,double acc,double edge=0.,int n=124){
       auto f=[&](double v){
          double q=from+v*len;
          V p=curve(q);
          if(abs(edge)>.01)p=p+normal*(edge*sin(q)*ring*pulse);
          return p;
       };
       auto w=[&](double u){
          double q=from+u*len;
          double radius=sqrt(sq(sin(q))+.69*sq(shortR/longR));
          return width*ring*pulse*taper(pow(u,acc),.78)*(.035+.965*S(0.,.233,radius));
       };
       stroke(col,f,w,n);
     };
     double q=curve.sweep+.6*cos(b*.86);
     double arc=(1.13+.225*sin(b*.67))*pi;
     double space=.21+.87*sq(sin(.51*d+.42*j))+.59*.65*G(t,64.91,1.23);
     if(h>0)stroke(j==0?cyan:blue,[&](double u){return curve(tau*u);},[&](double u){return h*ring*(j==0?1.97:1.47);},211);
     inkline(ink,q-.04,arc+.08,48,.84);
     inkline(k==1?cyan:blue,q,arc,43,.84);
     inkline(ink,q+arc+.15*space-.04,tau-arc-.66*space+.08,32,1.27);
     inkline(k==3?blue:cyan,q+arc+.15*space,tau-arc-.66*space,28,1.27);
     if(k%2==0){
       inkline(cyan,q+.35*arc,.681*arc,10.6,1.42,25.);
       inkline(ink,q+.15*arc,.46*arc,9.2,.97,-14.);
       inkline(bone,q-.01*arc,.427*arc,5.1,.63,35.);
       inkline(blue,q+arc+.13,.57*(tau-arc),5.1,1.02,9.);
       inkline(k==2?cyan:blue,q-1.3,1.54,2.67,.77,77.);
     }else{
       inkline(bone,q+arc+.14,.68*(tau-arc-.66*space),22.,.77,6.);
     }
     for(int m=0;m<5;m++){
       double a=q+arc+.24*m+.38*cos(t*2.05+m+j);
       V tan=(curve(a+.013)-curve(a-.013)).unit();
       V p=curve(a)+normal*(sin(a)*ring*(49+52*rnd(259*k+m)));
       pearl(p,tan,ring*(1.33+5.4*rnd(53*m+k)),1.68+1.76*rnd(67*m-k),m==2?bone:m%2?blue:cyan);
     }
     if(j!=0&&h>0){
        double theta=(1.38-.32*j)*d+1.91*j+.51*sin(1.21*d+j)+.36;
        double r=(j==1?23.:j==-2?13.:j==-1?8.6:16.)*h*ring*(.89+.255*sin(theta)+.12*song);
        V p=curve(theta);
        lens(j==-2||j==2?cyan:bone,curve,theta-.819,theta,r*.077,2.4,88);
        ball(p,1.27*r,ink);ball(p,r,j==-2?bone:j==2?cyan:blue);
        if(j==1||j==-2){
          ball(p+unit(theta*.55)*r*.19,.68*r,ink);
          double bearing=d*5.23+1.47*j;
          lens(cyan,[&](double a){return p+unit(a)*r*.847;},bearing,bearing+2.67,r*.168,.92,48);
          V satellite=p+V{r*1.9*sin(bearing),r*1.33*cos(bearing)}.rot(curve.tilt);
          ball(satellite,r*.21,bone);
        }
     }
   }
   // The compressed white glint leads continuously into the red point,
   // including the few frames when the orbit is viewed edge-on.
   if(H>.0001){
     double a=phaseRed();
     V correction=light-guide(a);
     auto f=[&](double u){return guide(a-u)+correction;};
     lens(ink,f,-.04,1.012,13.1*H,.53,76);
     lens(cyan,f,-.013,.97,9.2*H,.5,76);
     lens(bone,f,-.013,.55,5.4*H,.44,60);
     for(int i=0;i<6;i++){
       double u=.19+.132*i+.057*sin(t*2.17+i);
       V p=f(u),n=(f(u-.017)-p).unit();
       pearl(p+n.perp()*H*(7+22*sq(cos(5*u+t))),n,H*(4.7-.57*i),1.8,i%2?blue:bone);
     }
     ball(light,25.4*H,ink);
     lens(bone,[&](double u){return light+unit(u+a*1.9)*29.7;},.14,2.63,1.96*H,.54,38);
   }
 }
