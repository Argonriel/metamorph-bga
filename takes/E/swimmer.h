// One continuous silhouette. Tangent angles are integrated at equal arc
// lengths. A turn begins at the head and travels down the flexible spine.
struct Swimmer {
 static const int N=256;
 V spine[N+1],normal[N+1],eye;
 double t,phase,scale,swish,age,stretch,grow,bank,force,launch,lean,fan;
 Swimmer(double T):t(T) {
   const Mark<V> path[]={
    {13.,{842,439}},{13.16,{810,485}},{13.45,{1077,402}},{13.84,{1241,339}},{14.18,{1328,367}},{14.56,{1212,489}},
    {14.94,{1018,590}},{15.38,{982,454}},{15.81,{1102,319}},{16.125,{1283,320}},
    {16.57,{1302,519}},{16.927,{1154,563}},{17.295,{1064,469}},{17.62,{931,433}},
    {17.868,{971,454}},{18.03,{1072,421}},{18.2,{1218,382}},
    {18.35,{1505,331}},{18.50,{1838,288}},{18.65,{2223,245}},{18.87,{2789,186}}};
   const Mark<double> turn[]={
    {13.,-1.11},{13.26,-.286},{13.52,-.128},
    {13.863,-.223},{14.43,.245},{14.855,.069},{15.43,-.314},{15.9,-.118},
    {16.29,.341},{16.74,.20},{17.218,-.295},{17.69,.011},{18.168,-.245},{18.46,-.121}};
   const Mark<double> size[]={
    {13.,.464},{13.24,.618},{13.57,.842},{13.86,.961},{14.14,1.023},
    {14.69,.79},{15.385,.609},{15.89,.78},{16.142,1.052},{16.64,.837},{17.316,.636},
    {17.827,.569},{18.206,.624},{18.664,.544}};
   age=S(13.,13.741,t);
   grow=S(13.155,13.896,t);
   launch=S(18.134,18.67,t);
   stretch=S(13.,13.68,t);
   eye=mix(whirlCentre(t),track(t,path),S(13.06,13.539,t));
   eye.y-=43.*G(t,13.628,.198);
   phase=7.85*(t-12.65)+.27*sin(5*t)+1.04*S(13.62,13.98,t)+.96*S(14.695,15.31,t)+.81*S(15.93,16.41,t)+.98*S(17.17,17.6,t)+.86*S(18.0,18.29,t);
   scale=track(t,size);
   swish=.85+.25*sin(phase*.72+.52);
   bank=1.-.36*G(t,13.72,.166)-.42*G(t,15.16,.261)-.24*G(t,16.73,.23)-.35*G(t,17.68,.22)-.487*launch;
   lean=track(t,turn);
   if(t<13.9){
     age=max(age,S(12.24,12.975,t));
     stretch=1.;
     grow=max(grow,S(12.36,13.22,t));
     scale+=.249*S(12.38,12.913,t)*S(13.648,12.993,t);
     lean=mix(.255-.453*S(12.536,13.29,t),lean,S(13.082,13.581,t));
   }
   force=.95+.193*G(t,13.71,.327)+.275*G(t,15.12,.37)+.243*G(t,17.245,.266)+.42*G(t,18.107,.21);
   fan=(.774+.226*sin(phase-1.46))*(.87+.13*cos(phase*.6))*grow;
   V p=eye+unit(lean)*(138*scale*age)+unit(lean).perp()*(28*scale*age*bank);
   double length=scale*age*(977+158*grow+64*launch);
   for(int i=0;i<=N;i++){
     double u=i*1./N;
     double bend=(.017+.282*u+.18*u*u+.395*S(.39,.868,u))*sin(7.369*u-phase-.144);
     double kick=-.257*G(t,13.54+.48*u,.218)+.282*G(t,13.884+.44*u,.23)+.549*G(t,14.845+.52*u,.341)
        -.347*G(t,15.723+.39*u,.34)-.43*G(t,16.128+.5*u,.292)+.659*G(t,17.039+.49*u,.3)+.328*G(t,18.03+.4*u,.223);
     double a=lean+(bend*force+kick*S(.084,.562,u))*(1.-.848*launch)*stretch+3.89*u*(1.-stretch);
     V d=unit(a);
     if(i)p=p-d*(length/N);
     spine[i]=p;
     // Fan tips shear with the displaced water rather than folding over.
     normal[i]=unit(lean+(a-lean)*(1.-.617*S(.532,.903,u)*stretch)).perp();
   }
 }
 V pick(const V *a,double x) const {
    double p=sat(x)*N;int j=min(N-1,(int)p);
    return mix(a[j],a[j+1],p-j);
 }
 V at(double u,double y)const{
    double x=sat(u/.701);
    double w=pow(max(0.,sin(pi*pow(x,.81))),.881);
    w*=1.-.48*G(x,.842,.222)-.29*S(.845,1.,x);
    double h=136.*w*(1.+.067*sin(8*x-phase*.61))*(1.-.071*y);
    double v=sat((u-.628)/.372);
    double fin=pow(v,1.65)*(1.+.065*sin(7.*v+1.8));
    double frill=(1.+.069*sin(8.6*v+phase*.73))*(.932+.085*cos(phase*.72));
    double lobes=fin*frill*(89.+112*fan);
    h+=32.*G(u,.673,.142)*grow+lobes*grow;
    h+=19.*taper(u,.6)*(1.-grow);
    double axis=-8.*w*(1.-x)+fin*27.*sin(phase*.83+1.27);
    double d=(h*bank*mix(.285,1.,grow)*y+axis)*scale*age;
    double back=(.075+.008*cos(phase*.7))*pow(v,1.66)*(.966-.905*y*y+.147*y)*grow;
    double z=sat(u-back);
    return pick(spine,z)+pick(normal,z)*d;
 }
 void paint() const{
   if(age<.015)return;
   // Main pigment occupies the closed contour from nose to tail.
   auto shape=[&](){
     M(at(0,0));
     for(int i=1;i<=N;i++)L(at(i*1./N,-1));
     for(int i=1;i<=66;i++)L(at(1.,-1.+2.*i/66));
     for(int i=N-1;i>=0;i--)L(at(i*1./N,1));
     closep();
   };
   auto accent=[&](C c,double a,double b,double from,double to,double width,double curve,double bias=.84){
     auto p=[&](double u,double s){
       double y=mix(from,to,u)+curve*sin(pi*u)+s*width*taper(pow(u,bias),.88);
       return at(mix(a,b,u),y);
     };
     band(c,[&](double u){return p(u,1);},[&](double u){return p(u,-1);},142);
   };
   auto slit=[&](C c,double a,double b,double from,double to,double height,double arc,double skew=.83){
     auto p=[&](double u,double s){
       double v=.5-.5*cos(u*pi);
       double y=mix(from,to,v)+arc*sin(v*pi)+s*height*pow(sin(u*pi),skew)*(.77+.45*v);
       return at(mix(a,b,v),y);
     };
     band(c,[&](double u){return p(u,1);},[&](double u){return p(u,-1);},64);
   };
   if(t<13.749){
       double a=S(12.34,12.963,t)*S(13.749,13.085,t);
       shape();fill(ink);
       for(int s:{-1,1}){
         auto bank=[&](double u,double r){
           return at(u,s*(1.-.06*(1.-r)*S(13.,13.306,t)))+pick(normal,u)*s*r*a*(61.+22.*sin(8.*u-phase*.4+s))*taper(u,.9);
         };
         band(ink,[&](double u){return at(u,s*.3);},[&](double u){return bank(u,.48);},191);
         band(s<0?cyan:blue,[&](double u){return bank(u,0.);},[&](double u){return bank(u,1.);},181);
         swipe(s<0?bone:cyan,[&](double u){return bank(.035+.66*u,.83);},2.26*a,.79,130);
       }
       if(t<13.0)return;
   }
   shape();fill(cyan);
   save();shape();clip();
   double u=.5+.5*cos(phase*.69);
   accent(blue,-.014,.998,.81,.24,.426,.15+.12*u,1.21);
   accent(blue,.029,.62,.95,.11,.245,-.28+.18*u);
   accent(bone,.162+.026*u,.665,.754,-.28,.086,-.21+.14*u);
   accent(bone,.015,.33,-.47,-.967,.069,-.152+.075*cos(phase*.82));
   accent(cyan,.42,1.,.301,-.71,.221,-.045);
   accent(blue,.491,.993,-.05,-.82,.146,.03);
   accent(bone,.607,.91,-.204,-.73,.066,-.052);
   accent(ink,.723,.973,.174,.654,.116,.034);
   accent(cyan,.74,1.,.14,.34,.091,.056);
   accent(bone,.772,.984,.74,.827,.037,-.053);
   // Openings stay local to the dorsal bank and trailing fin. A broad
   // unbroken strip through the trunk remains visible throughout the turn.
   double m=S(13.327,13.963,t)*(.816+.149*cos(phase*.54))*(1.-launch);
   double x=.362+.035*sin(phase*.36);
   if(m>.003){
     slit(blue,x-.162*m,x+.162*m,-.16,-.438,.33*m,-.04,1.28);
     slit(ink,x-.146*m,x+.117*m,-.18,-.384,.272*m,-.042,1.22);
     slit(ink,x+.145*m,x+.242*m,-.451,-.623,.15*m,.018);
     slit(blue,x+.018*m,x+.164*m,-.684,-.752,.09*m,-.041);
     for(int j=0;j<5;j++){
        double s=.59+.052*cos(j+.518*phase);
        double d=(.0103-.00157*j)*m;
        double a=x-(.136-.021*j)*m;
        slit(j==2?blue:ink,a-d,a+d,-s,-s-.037,d*8.1,0.);
     }
     slit(ink,.716,.904,-.07,-.64,.145*m,-.087);
     slit(ink,.817,.931,-.701,-.816,.082*m,-.033);
     slit(blue,.847,.958,-.109,-.301,.081*m,.04);
   }
   pop();
   if(t<13.826){
      double front=S(13.,13.826,t);
      auto edge=[&](double u,double s){
         double reveal=S(.348*u,.659+.341*u,front);
         double m=.22*sin(6*u+1.43*t)*reveal;
         return at(u,m+s*(1.-reveal));
      };
      M(at(0,0));
      for(int i=1;i<=N;i++)L(edge(i*1./N,-1));
      for(int i=1;i<=66;i++)L(edge(1,-1.+2.*i/66));
      for(int i=N-1;i>=0;i--)L(edge(i*1./N,1));
      closep();fill(ink);
   }
 }
 // An alternative dark silhouette enclosed in a single unbroken wave.
 void cutout()const{
   if(age<.015)return;
   double bloom=S(13.117,13.861,t);
   auto membrane=[&](double u,double y){
     double flare=(.875+.125*sin(phase*.763))*(.55+.45*cos(phase*.711+4.7*u));
     
     double outer=1.+bloom*(.20+.45*G(u,.55,.173)+.265*G(u,.35,.15)*flare+.04*sin(19.2*u+phase));
     return at(u,y*.84)+pick(normal,u)*((outer-.84)*y*bank*scale*age*(104*taper(u/.747)+46*G(u,.691,.136)));
   };
   auto section=[&](C c,double a,double b,double y,double z,double w,double slope,double exp){
     auto side=[&](double u,double s){
       double v=.5-.5*cos(pi*u);
       return membrane(mix(a,b,v),mix(y,z,v)+slope*sin(v*pi)+s*w*pow(sin(pi*v),exp));
     };
     band(c,[&](double u){return side(u,1);},[&](double u){return side(u,-1);},169);
   };
   auto outline=[&](){
      M(membrane(0,0));
      for(int i=1;i<=N;i++)L(membrane(i*1./N,-1));
      for(int i=1;i<=60;i++)L(membrane(1.,-1.+2.*i/60));
      for(int i=N-1;i>=0;i--)L(membrane(i*1./N,1));
      closep();
   };
   outline();fill(cyan);save();outline();clip();
   section(blue,.019,.859,.87,.34,.327,.03,.7);
   section(blue,.261,.967,-.87,-.33,.204,.28,.91);
   section(blue,.74,.986,.48,.785,.101,.116,.82);
   section(bone,.008,.158,-.34,-.869,.091,-.17,.67);
   section(cyan,.485,.884,.392,.12,.234,.079,.87);
   section(ink,.733,.946,-.24,-.507,.119,-.209,.68);
   section(ink,.734,.965,.076,.569,.177,.053,1.21);
   section(ink,.212,.514,-.721,-.94,.061,-.047,.811);
   section(ink,.113,.193,-.693,-.781,.037,-.04,.66);
   section(bone,.293,.632,.633,.71,.072,.16,.91);
   auto body=[&](double u,double dir){
     double x=.036+.67*u;
     double w=taper(pow(u,.725),.71)*(.677+.059*cos(phase*.362+5*u)-.124*G(u,.715,.142));
     double axis=-.051-.086*G(u,.116,.189)+.041*sin(4.26*u+phase*.43);
     return membrane(x,axis+dir*w);
   };
   band(ink,[&](double u){return body(u,-1);},[&](double u){return body(u,1);},224);
   for(int i=0;i<5;i++){
     double u=.293+.094*i+.025*sin(phase*.316+.47*i);
     V p=body(u,.05),q=body(u-.012,.05);
     pearl(p,q-p,scale*bloom*(10.2-i*1.46)*(.906+.279*sin(phase*.59-.71*i)),2.62,bone);
   }
   pop();
 }
};
