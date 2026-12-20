// Material coordinates ride the current. Closed level sets split at the moving
// saddles of the field; the higher levels are lifted off the plane in projection.
struct Relief {
 const Flow &o;
 double t,kick,snap,b,phase,live,kun,arch,roll,rise,depth,H,tilt,view,unfold;
 V axis;
 Relief(const Flow& f):o(f),t(f.t),kick(f.beat.kick),snap(f.beat.snap){
   b=t-100.;
   phase=2.618*b+.29*f.beat.travel;
   live=S(99.87,101.63,t)*S(113.65,111.8,t);
   kun=S(104.52,105.98,t)*S(110.95,109.57,t);
   arch=S(100.92,102.49,t)*S(105.93,104.68,t);
   unfold=S(109.77,110.64,t)*S(113.03,111.57,t);
   static constexpr Mark<V> center[]={
    {99.66,{1112,305}},{100.31,{895,258}},{101.11,{650,438}},{101.75,{763,571}},
    {102.48,{919,442}},{103.19,{815,489}},{103.95,{685,382}},{104.68,{817,506}},
    {105.15,{755,509}},{105.61,{701,440}},{106.75,{791,423}},{107.55,{850,358}},
    {108.04,{759,375}},{108.69,{733,538}},{109.13,{765,451}},{109.68,{883,503}},
    {110.45,{775,486}},{111.31,{663,401}},{112.05,{846,363}},{112.82,{1011,470}},{113.77,{722,461}}};
   static constexpr Mark<double> size[]={{99.7,193},{100.82,460},{101.78,633},{102.51,615},{103.29,787},{103.9,623},{104.81,858},{105.21,937},{105.7,737},{106.32,646},{107.17,543},{108.05,760},{108.72,632},{109.64,812},{110.47,670},{111.38,565},{112.08,808},{112.78,452},{113.71,224}};
   static constexpr Mark<double> angle[]={{99.7,-.46},{100.9,-.24},{101.55,.18},{102.53,-.259},{103.21,-.071},{103.86,.27},{104.66,.14},{105.33,-.33},{106.15,-.42},{107.16,-.297},{107.74,.099},{108.06,.21},{108.92,-.37},{109.68,-.22},{110.19,-.095},{110.91,.27},{111.67,-.18},{112.31,-.35},{113.6,-.08}};
   static constexpr Mark<double> pitch[]={{99.7,.24},{101.04,.12},{102.35,.48},{103.24,.85},{103.99,.1},{104.76,-.34},{105.72,.44},{106.6,.2},{107.1,.44},{107.7,.73},{108.25,.48},{109.31,.17},{110.28,.64},{111.26,1.1},{112.2,.79},{113.4,.53}};
   axis=track(t,center);
   tilt=track(t,angle);
   view=track(t,size)*(1.+kick*.039+snap*.015)*(1.-.068*G(t,106.488,.63));
   roll=track(t,pitch);
   depth=sin(roll)*(.165+.161*unfold);
   H=cos(roll);
   rise=.106*arch-.059*unfold;
 }
 V project(double x,double y,double z)const{
   // Two independent shears preserve the fine slivers at the rolling edges.
   double u=x+.076*sin(2.4*x+1.9*y+phase*.69)+.116*y*sin(1.9*x-.69*phase)+.026*cos(5.82*y+phase);
   double w=.136*sin(3.77*u-.91*phase)+.042*sin(6.18*u-1.12*phase);
   double e=abs(u);
   double fork=-.209*exp(-sq((e-.44)/.32))+.056+.156*e*e*cos(phase-.21*u);
   double a=1.-S(-.77,.54,u);
   double swell=sin(3.08*u-1.74*b+.31)*(.086+.218*a)+.015*sin(5.3*u-4.12*b);
   w=mix(w,fork+.26*w,arch);
   w=mix(w,swell*.71,kun);
   double ny=y*(1.+.110*sin(4.*u-.81*phase)+.091*cos(6.2*u+.839*phase))+.017*cos(8.*u+2.94*y-.911*phase);
   V p={u+.044*z*sin(phase*.51),w+ny*H+rise-depth*(z-.48)};
   return axis+p.rot(tilt)*view;
 }
 V dotplace()const{
   V starting=o.screen(o.lead);
   double u=.21*sin(phase*.69)+.056*sin(phase);
   u=mix(u,.397+.017*cos(phase),kun);
   double y=mix(.02+.076*sin(phase-.57),.048,kun);
   return mix(starting,project(u,y,.619-.367*kun),S(100.02,102.176,t)*S(113.59,111.93,t));
 }
 static constexpr int W=370,Y=220,N=W*Y;
 static constexpr double unitSize=.010;
 struct Contours {
   vector<float> vals;
   vector<int> to;
   const Relief &r;
   Contours(const Relief &p):vals(N,0.f),to(2*N,-1),r(p){}
   void peak(double a,double b,double w,double h,double value,double phi=0.){
     if(abs(value)<.00001)return;
     double A=sin(phi),B=cos(phi);
     int x=int(a/unitSize)+W/2,y=int(b/unitSize)+Y/2;
     int dx=int(2.85*hypot(B*w,A*h)/unitSize)+3;
     int dy=int(2.85*hypot(A*w,B*h)/unitSize)+3;
     double c=1./(w*w),d=1./(h*h);
     for(int j=max(1,y-dy);j<=min(Y-2,y+dy);j++){
       double v=(j-Y/2)*unitSize-b;
       for(int i=max(1,x-dx);i<=min(W-2,x+dx);i++){
         double u=(i-W/2)*unitSize-a;
         double q=c*sq(B*u+A*v)+d*sq(B*v-A*u);
         if(q<8.)vals[j*W+i]+=float(value*(exp(-q)-.0003354626));
       }
     }
   }
   V cross(int edge,double h)const{
     int q=edge%N,d=edge>=N?W:1;
     double f=(h-vals[q])/(vals[q+d]-vals[q]);
     return {(double(q%W-W/2)+(d==1?f:0.))*unitSize,(double(q/W-Y/2)+(d==1?0.:f))*unitSize};
   }
   void trace(double h,double z,C shade) {
     // Each crossing has just one successor. Follow the boundary with the
     // high side to the left, including the opposite winding of inner holes.
     vector<int> touched;
     auto seg=[&](int a,int b){to[a]=b;touched.push_back(a);};
     for(int j=0;j<Y-1;++j)for(int i=0,K=j*W;i<W-1;++i,++K){
       double a=vals[K],b=vals[K+1],c=vals[K+W+1],d=vals[K+W];
       int code=(a>h)+2*(b>h)+4*(c>h)+8*(d>h);
       if(code==0||code==15)continue;
       int T=K,R=K+N+1,B=K+W,L=K+N;
       switch(code){
         case 1:seg(L,T);break; case 2:seg(T,R);break;case 4:seg(R,B);break;case 8:seg(B,L);break;
         case 3:seg(L,R);break;case 6:seg(T,B);break;case 9:seg(B,T);break;case 12:seg(R,L);break;
         case 14:seg(T,L);break;case 13:seg(R,T);break;case 11:seg(B,R);break;case 7:seg(L,B);break;
         case 5:if((a-h)*(c-h)>(b-h)*(d-h)){seg(L,B);seg(R,T);}else{seg(L,T);seg(R,B);}break;
         case 10:if((a-h)*(c-h)<(b-h)*(d-h)){seg(T,L);seg(B,R);}else{seg(T,R);seg(B,L);}break;
       }
     }
     if(touched.empty())return;
     int rings=0;
     for(int id:touched){
       if(to[id]<0)continue;
       VV points;
       int q=id;
       while(q>=0&&to[q]>=0){
         V p=cross(q,h);
         points.push_back(r.project(p.x,p.y,z));
         int next=to[q];to[q]=-1;q=next;
       }
       if(points.size()<3)continue;
       int n=points.size();M((points[0]+points[n-1])*.5);
       for(int i=0;i<n;i++){
          V m=points[i],p=points[(i+n-1)%n],u=points[(i+1)%n];
          B(m+(p-m)/6,m+(u-m)/6,(m+u)*.5);
       }
       closep();rings++;
     }
     if(rings){color(shade);cairo_fill(g);}
   }
 };
 void paint()const{
   if(live<.005)return;
   // A handful of satellite strokes shear away from the contour hull.
   for(int j=0;j<9;j++){
      int key=j*54+127;
      double s=j%2?1.:-1., v=s*(.389+.276*rnd(key+1));
      double lane=.22+.31*rnd(key+7), u=-1.482+j*.318+.16*sin(phase*.53+j);
      double span=lane*(1.+.2*sin(phase+j));
      auto trail=[&](double q){
         double x=u+span*q;
         return project(x,v+.062*cos(3.56*x-.49*phase+j),.23);
      };
      double w=live*(.89+.86*cos(phase+j*.92))*(.21+.69*kun+.297*arch);
      if(j%2==0)lens(j%4==0?cyan:blue,trail,-1.,1.,w,.7,76);
      for(int m=0;m<7;m++){
        int k=key*19+m;double q=.71*rnd(k+3)+.179*cos(phase*.82+j+.46*m);
        V delta=(trail(q+.005)-trail(q-.005)).unit();
        V p=trail(q)+delta.perp()*(13+62*rnd(k+2))*s;
        double r=(1.54+5.95*sq(rnd(k+6)))*(.69+.31*cos(phase*1.68+j+m))*live*(.87+.31*snap);
        pearl(p,delta,r,1.15+rnd(k+4)*2.7,m%5==0?bone:j%2?blue:cyan);
      }
   }
   Contours c(*this);
   double k=kun,g=arch,A=phase,pulse=.08*kick+.028*snap;
   // The lateral peaks separate into islands as the pressure front passes.
   for(int i=0;i<7;i++){
      int who=i*19+725;
      double x=-1.148+.38*i+.108*sin(A*.77+i*1.96);
      double w=.21+.084*rnd(who+5)+.042*sin(1.17*A+i);
      double h=.124+.083*rnd(who+4)+.051*cos(.71*A+2.22*i);
      double y=.103*sin(2.51*x+1.62*b)+.13*cos(A*.577+4.61*i);
      double v=.72+.24*sin(A*.869+2.51*i)+pulse+.132*cos(A+3*x);
      c.peak(x,y,w,h,(1.-k)*v,.273*cos(A*.77+3.21*i));
      c.peak(x+.076*cos(A*.28+i),-.89*y+.26*cos(i*4.81+A*.418),.196,.074,(1.-k)*(.491+.22*sin(i*3.23+A*.862)),.34*sin(A*.561+i));
   }
   c.peak(.015,-.004,.88,.261,.419*(1.-k));
   c.peak(.05,.011,.948,.312,.18*(1.-k));
   c.peak(.087,.066,.53,.102,-.77*g,.25*cos(.58*A));
   // Asymmetric crest and low body. A broad undercut hints at a folded wing.
   c.peak(.38,-.045,.454,.272,(.91+pulse)*k);
   c.peak(.05,.006,.547,.187,.683*k);
   c.peak(.731,.018,.305,.152,.635*k,.084);
   c.peak(-.329,.008,.546,.102,.614*k);
   c.peak(-.659,.0,.228,.064,.419*k);
   c.peak(.4,-.19,.35,.139,.28*k);
   c.peak(.353,.029,.319,.089,-(.857+.043*cos(A))*k,.029);
   c.peak(.435,.074,.259,.073,-(.433+.034*sin(A))*k,.083);
   c.peak(-.111,-.136,.179,.036,-.323*k,-.088);
   double wing=.717+.199*cos(A-.65),mass=.635+.154*cos(A);
   c.peak(-.058,.208,.261,.067,k*mass,-wing);
   c.peak(-.219,.315,.196,.052,k*mass*.66,-.521);

   c.peak(-.132,-.186,.164,.054,.319*k,.432);
   c.peak(-.901,-.123,.255,.057,(.417+.103*sin(A))*k,.62+.11*sin(A));
   c.peak(-.925,.121,.261,.057,(.458+.073*cos(A))*k,-.62-.15*cos(A));
   for(int i=0;i<11;i++){
      double x=-1.12+.221*i+.143*sin(phase*.776+i);
      double y=(i%2==0?1.:-1.)*(.376+.084*sin(A*.62+i*2.73));
      double mag=.304+.322*cos(A*1.08+3.73*i);
      c.peak(x,y+.06*sin(phase+i),.125+.061*rnd(i+25),.037+.039*rnd(i+55),mag*(1.-.97*k),.196*sin(phase*.7+i*2.84));
   }
   for(int j=0;j<Y;j++)for(int i=0;i<W;i++) {
      double edge=S(0.,32.,min(i,W-1-i))*S(0.,22.,min(j,Y-1-j));
      float &v=c.vals[j*W+i];
      if(k>0 && i>W/2 && i<W/2+84 && j>Y/2-18 && j<Y/2+27){
          double u=(i-W/2)*unitSize-.39;
          double y=(j-Y/2)*unitSize-.063;
          double f=(sq(u/.238)+sq((y-.073*u)/.092));
          if(f<2.) v=mix(double(v),.243+.041*f,S(2.,.25,f)*S(.39,.91,k));
      }
      v*=float(edge*live);
   }
   struct Stripe {double h,w; C c;};
   const Stripe sets[]={
    {.065,.0039,blue},{.105,.0072,cyan},{.158,.021,blue},{.225,.014,blue},
    {.308,.058,cyan},{.399,.012,bone},{.474,.022,blue},{.563,.093,blue},
    {.699,.018,cyan},{.791,.078,cyan},{.924,.019,bone},
    {1.03,.083,blue},{1.18,.043,cyan},{1.31,.011,cyan},{1.454,.052,blue},{1.57,.01,bone}};

   for(auto l:sets){
     double shift=.054*l.h*sin(A*.62-2.44*l.h);
     double h=l.h+shift;
     double w=l.w*(.993+.107*cos(A*.91+4.2*l.h))*(1.+.117*snap+.060*kick);
     double z=l.h*(.79+.24*unfold);
     c.trace(h,z,l.c);
     c.trace(h+w,z+.005,ink);

   }
 }
};
