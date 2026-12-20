// The sea meadow. Coordinates in the travelling shot are measured along the
// current. Every stem has a designated place and time where the seed grazes it.
extern "C" void cairo_set_fill_rule(Context*,int);
namespace Garden {
constexpr double zero=134.396;
// Route and screen bearing are independent so the camera can arc past the seed.
static const Mark<V> route[]={
 {-1.,{0,0}},{0.,{0,0}},{.59,{162,-314}},{1.18,{354,-193}},{1.86,{543,-335}},
 {2.4,{830,-79}},{3.1,{1105,-302}},{3.6,{1387,-225}},{4.2,{1615,-181}},
 {4.8,{1933,157}},{5.4,{2300,55}},{6.,{2537,-71}},{6.6,{2787,87}},
 {7.2,{3159,245}},{7.8,{3510,-44}},{8.4,{3741,-156}},{9.0,{3992,-204}},
 {9.6,{4225,63}},{10.22,{4360,-80}},{10.8,{4401,-212}},{11.4,{4551,-343}},
 {12,{4638,-292}},{12.6,{4781,-352}},{13.2,{5010,-314}},{13.78,{5243,-219}},
 {14.4,{5484,-73}},{15.0,{5728,-196}},{15.6,{5993,-127}},{16.2,{6425,-293}},
 {16.8,{6804,-372}},{17.4,{7074,-264}},{18.0,{7283,-125}},{18.6,{7410,-17}},{19.2,{7499,42}}};
static V anchor(double u){
 static const Mark<V> path[]={
 {-1.22,{800,520}},{-.946,{800,520}},{-.39,{800,482}},{.0,{800,431}},
 {.6,{892,229}},{1.2,{928,350}},{1.92,{761,220}},{2.41,{636,497}},{3.18,{753,254}},
 {4.05,{931,281}},{4.79,{1059,510}},{5.5,{891,422}},{6.03,{760,342}},{7.19,{609,536}},
 {7.95,{756,375}},{8.85,{934,211}},{9.6,{848,531}},{10.56,{670,402}},
 {11.29,{595,341}},{12.1,{813,303}},{12.77,{981,322}},{13.57,{959,471}},
 {14.39,{798,558}},{15.02,{612,374}},{15.65,{693,415}},{16.74,{952,231}},
 {17.52,{898,350}},{18.28,{768,296}},{18.9,{791,416}},{19.10,MID},{19.2,MID}};
 return track(u,path);
}
V core(double t){return anchor(t-zero);}
// Arrivals of the string attacks and the accompanying, slightly displaced pick.
static double pick(double t){
 double amp=0;
 int q=max(0,int(floor(t/.60))-1);
 for(int i=q;i<=q+2&&i<32;i++){
  double h=i*.60;
  if(i%16>=8 && i%16<=11)h-=.15;
  double z=t-h;
  amp=max(amp,G(z,.007,z<.007?.054:.197));
 }
 return amp;
}
struct Glide{
 double t,z,angle,hit;
 V centre,look;
 Glide(double u):t(u){
   static const Mark<double> size[]={{-.9,1.},{0.,1.25},{.6,1.34},{1.5,1.03},{2.43,1.26},{3.42,.8},
    {4.24,.75},{4.87,1.04},{5.9,1.25},{7.2,.8},{8.48,.98},{9.6,1.185},{10.7,1.65},
    {11.39,2.19},{12.69,1.69},{13.69,1.13},{14.44,.865},{15.55,.72},{16.29,.785},{17.6,1.03},{18.8,1.35},{19.2,1.315}};
   static const Mark<double> bank[]={{-1.,0.},{0.,0.},{1.08,.149},{2.42,-.218},{3.83,-.083},{5.03,.258},
    {6.18,-.07},{7.18,-.16},{8.5,.097},{9.6,.28},{10.55,.118},{11.74,-.598},{12.44,-.49},{13.11,-.155},
    {14.26,.145},{15.65,.22},{16.9,-.136},{18,.084},{19.2,0.}};
   centre=track(t,route);look=anchor(t);hit=pick(t);
   z=track(t,size)*(1.+.017*hit);
   angle=track(t,bank);
 }
 V screen(V p)const{return look+((p-centre)*z).rot(angle);}
 void use()const{tr(look);turn(angle);sc(z);tr(centre*(-1.));}
};
static V bez(V a,V b,V c,V d,double q){
 double w=1.-q;return a*(w*w*w)+b*(3.*w*w*q)+c*(3.*w*q*q)+d*(q*q*q);
}
// A folded blade is assembled in polar coordinates. The radial secondary
// veins can either be windows through the leaf or inlaid pigment.
struct Blade {
 double half,rake,bend,flutter,phase,fork;
 int key;
 V point(double q,double v)const{
   double notch=.22*G(q,fork,.095)+.081*G(q,fork-.56,.086)+.058*G(q,fork+.493,.095);
   double scallop=.025*sin(17.51*q+phase)+.014*cos(32.13*q+2.4);
   double reveal=S(.076,.931,half);
   double rad=1.+(.037*q-.266*q*q)+reveal*(.034*q+.176*q*q-notch+scallop+.059*cos(q*5.2+phase));
   double ang=(q*half*(.58+.42*v)+rake*(1.-v))+.027*sin(q*7.4+3*v-phase)*v*reveal;
   double len=v*rad;
   double bow=bend*(1.-v)*v+.099*sin(phase+4.6*v+q)*v*v*reveal;
   return {len*sin(ang)+bow,-len*cos(ang)-.086*q*len*flutter*reveal};
 }
 void outer(){
   M({0,0});
   for(int j=1;j<=32;j++)L(point(-1.,j/32.));
   for(int j=1;j<=264;j++)L(point(j/132.-1.,1.));
   for(int j=31;j>=0;j--)L(point(1.,j/32.));
   closep();
 }
 void pod(double left,double right,double base,double top,double tilt,int n){
   auto edge=[&](double a){
     double u=.5-.5*cos(a);
     double m=mix(left,right,.5+tilt*(u-.49)+.453*sin(a));
     return point(m,mix(base,top,u));
   };
   M(edge(0.));for(int j=1;j<n;j++)L(edge(tau*j/n));closep();
 }
 void shape(C primary,C accent,C fine,bool open,int n){
   auto windows=[&](){
     for(int i=0;i<n;i++){
       double s=-.934+1.868*i/n;

       double w=1.868/n;
       double mid=s+.51*w;
       int k=key+691*i;
       if(abs(mid-fork)<.089)continue;
       double top=.63+.29*rnd(k+3),foot=.33+.165*rnd(k+9);
       double width=.57+.23*rnd(k+5);
       double angle=.09*(rnd(k)-.5);
       pod(mid-w*.5*width,mid+w*.5*width,foot,top,angle,48);
       if(i%3!=0)pod(mid-w*.31,mid+w*.31,foot-.133,foot-.031,angle,22);
     }
   };
   outer();
   if(open){windows();cairo_set_fill_rule(g,1);}
   fill(primary);
   if(open)cairo_set_fill_rule(g,0);
   else{windows();fill(accent);}
   auto edge=[&](double q,double a,double b,double width,C c){
      band(c,[&](double u){return point(q,mix(a,b,u));},
       [&](double u){return point(q+width*taper(u,.733),mix(a,b,u));},32);
   };
   edge(-.978,0,.987,.103,accent);edge(.967,0,.964,-.081,fine);
   edge(fork,0,.96,.082,accent);
   edge(fork,0,.74,-.042,fine);
   for(int i=1;i<n;i++){
      double q=-.934+1.868*i/n;
      int k=key+193*i;
      edge(q,.051+rnd(k)*.316,.8+.19*rnd(k+5),.18/n,i%3?accent:fine);
      if(primary==ink && n>10){
         double w=.043+.013*sin(phase*1.74+q*4.2);
         pod(q-.5*w,q+.5*w,.801,.893,.04,18);fill(i%2?accent:fine);
         pod(q-.37*w,q+.37*w,.932,.978,.01,12);fill(i%2?fine:accent);
         if(i%2==0){
           edge(q+.022,.191,.72,.012,blue);
           edge(q+.056,.063,.31,.021,fine);
         }
      }
      if(i%4==1){
       V u=point(q,1.),a=point(q,.71),b=u+(u-a)*(.44+.46*rnd(k));
       V drift=(u-a).unit().perp()*.027;
       M(a);B(u-drift,u,b);B(u+drift,u,a);fill(primary);
      }
   }
   for(int i=0;i<2;i++){
     double a=i?.067:-.984,b=i?.881:-.224;
     band(accent,[&](double u){return point(mix(a,b,u),.976);},
          [&](double u){return point(mix(a,b,u),.976-.049*taper(u));},43);
   }
 }
};
// Wind-carried pollen and distant horizontal reflections. Long intervals of
// the current pass in the direction opposite to the moving camera.
void breeze(const Glide& c){
 double d=c.t, on=S(-.073,.49,d);
 if(on<.001)return;
 for(int j=0;j<5;j++){
   double freq=(.27+.31*rnd(j*453)),height=(j<3?-1.:1.)*(349.+59*cos(tau*rnd(j*476)))+450.;
   auto F=[&](double a){
     double x=800+1490*a;
     double arc=72*sin(.0033*x+freq*d+1.18*j)+51*cos(.0053*x-.51*d+.536*j);
     return V{x,height+arc+.31*(c.look.y-450.)+.53*c.angle*(x-800)};
   };
   double x=ff((-.113-rnd(271*j)*.052)*d+.84*sqrt(double(j)+1.)) *2.-1.;
   double q=.206+.25*sq(cos(2.61*j+d*.681));
   double pulse=S(1.,.53,abs(x))*on;
   C col=j%3==0?blue:cyan;
   double r=(3.6+5.1*sq(cos(d*.92+j)))*pulse;
   lens(col,F,x-q,x+q,r,.71,63);
   if(r>7.1)lens(bone,F,x-.94*q,x+.19*q,r*.26,.57,37);
   for(int k=0;k<5;k++){
     double v=x+q*(1.+.067*k);
     V f=F(v);
     pearl(f+V{.0,17*sin(7*v+d+j*.4)},F(v-.004)-f,r*(.49+.3*rnd(44+k*j)),1.25+.36*k,col);
   }
 }
 for(int j=0;j<67;j++){
   int i=j*177;
   double b=ff(rnd(i+3)+.092*d-.000037*c.centre.y);
   V p={1940*ff(rnd(i)-.000141*c.centre.x-.037*d)-157+47*sin(tau*b),1030-1150*b+28*cos(d*1.13+j)};
   double w=taper(b,.62)*on*(.81+4.61*pow(rnd(i+2),2.43));
   pearl(p,{-.86+.14*sin(d*1.7+i),-1.},w,1.21+1.16*rnd(2*i),j%3?cyan:blue);
 }
}
void pluck(const Glide& c){
 // The tail of each pick recedes before the next attack, leaving an unbroken
 // gliding trajectory under the red seed rather than a chain of dotted marks.
 double u=c.t;
 if(u<-.14)return;
 for(int n=0;n<3;n++){
   auto f=[&](double a){
     double b=a*(.56+.13*n);
     V q=track(u-b,route);
     V dir=(track(u-b+.006,route)-track(u-b-.006,route)).unit();
     return q+dir.perp()*((n-1)*18.*taper(a)+17*sin(7*a-u*5.62+n)*a);
   };
   lens(n==0?bone:n==1?blue:cyan,f,.034,1.,(n==1?5.2:2.1)*S(.0,.35,u)/c.z,.59,57);
 }
 for(int n=max(0,int((u-1.67)/.6));n<=min(31,int((u+.2)/.6));n++){
    double at=.6*n;
    if(n%16>=8&&n%16<=11)at-=.151;
    double age=u-at;
    if(age<.0||age>1.66)continue;
    V p=track(at,route);
    bool up=n%4==0||track(at-.16,route).y+track(at+.16,route).y<2*p.y;
    int m=n%4==0?23:11;
    double k=n%4==0?1.18:.76;
    for(int j=0;j<m;j++){
       int h=n*643+19*j;
       double z=(age-(j%4==0?.149:0.)-.054*rnd(h))/(.52+rnd(h+1)*.88);
       if(z<=0||z>=1)continue;
       double a=(up?-1:1)*pi*.5+(rnd(h+2)-.48)*2.96;
       double r=k*(79+221*rnd(h+4));
       V v=unit(a-.39*z);
       V q=p+v*(r*(1.-sq(1-z)))+V{37*z,-48*z*z};
       C col=j%4==1?cyan:j%8==0?ink:blue;
       double w=(2.79+sq(rnd(h+6))*7.66)*k*taper(z,.52);
       if(j%6==2){
         ellipse(q,w*1.77,w*1.39,a,col);
         ellipse(q,w*1.33,w*1.07,a,bone);
       }else pearl(q,v,w,1.08+3.16*sq(1.-z),col);
    }
    for(int j=0;j<3;j++){
      double h=age-.073*j;
      if(h<0||h>.51)continue;
      double d=h/.51;
      double r=(124.-j*24)*k*(.06+1.-sq(1.-d));
      double w=(j==0?5.8:2.71)*(1.-d)*S(0.,.117,d)*k;
      double slope=sin(n*1.57+.37)*.38;
      arclet(p,r*1.21,r*(.37+.2*d),slope,(up?0:pi)+.83*d,2.19,w,j==0?cyan:j==1?blue:bone);
    }
 }
}

struct Stem{double at,H,tilt,span;int side,style;};
static const Stem stems[]={
 {0.,287,.11,1.23,1,0},{1.20,178,.39,.99,1,1},{1.8,162,-.44,.86,1,3},
 {2.4,283,-.114,1.27,1,2},{3.00,134,-.26,.91,1,1},{3.6,249,.35,1.081,1,0},{4.2,155,-.47,.67,-1,1},
 {4.8,345,.42,1.23,1,3},{5.4,234,.175,1.02,-1,1},{6.,197,-.32,.85,1,2},
 {6.6,253,-.42,1.08,-1,0},{7.2,324,.31,1.38,1,0},{7.8,160,.53,.74,1,2},{8.4,251,-.39,.914,1,2},
 {9.,194,.39,.93,-1,3},{9.6,532,.4,1.14,1,1},{12.,238,-.49,1.04,-1,2},
 {13.2,212,.234,1.2,1,2},{13.8,111,.329,.77,1,3},{14.4,337,-.22,1.21,1,0},
 {15.,193,.15,.93,-1,1},{15.6,213,.27,.94,1,3},{16.2,293,-.24,1.24,1,0},{16.8,166,-.34,.88,1,2},
 {17.4,275,.52,1.31,1,1},{18.6,249,-.13,1.15,1,2}};
// Pan and roll at a different rate in the distant layers. As the camera
// descends between the banks the sky turns into a sinuous band of light.
static void through(const Glide& c,double depth){
 tr(V{800,450}+(c.look-MID)*depth);
 turn(c.angle*(.57+.43*depth));
 sc(1.+(c.z-1.)*depth);
 tr({-c.centre.x*depth,-c.centre.y*depth});
}
static double arcY(double x,double t,double l,int j){
 double p=.0048*x+1.81*l+t*(.63+.132*j);
 return 55*cos(p)+29*sin(2.721*p+1.84*l-.37*t)+78*sin(.00193*x-.625*t+.42*l)+65*cos(x*.0018-.85*l);
}
void shelf(const Glide& c,bool under){
 double x0=c.centre.x*.53,u=c.t;
 double sky=S(-.19,1.01,u),ceiling=S(2.29,4.14,u)*S(13.2,7.85,u)+.86*S(12.58,14.45,u)*S(16.82,15.17,u);
 double y0=under?338.+712.*(1.-sky):(-418.-867.*(1.-ceiling));
 double side=under?1.:-1.;
 double level=y0;
 if(under)level-=71*G(u,4.63,1.38)+361*S(14.3,17.9,u);
 save();through(c,.53);
 for(int j=0;j<3;j++){
    double scale=under?1.12:.83;
    auto wave=[&](double q){
      double x=x0+2300*q;
      return V{x,level+side*(j*96.+scale*arcY(x,u,j,under?1:0))};
    };
    C k=j==0?cyan:j==1?blue:ink;
    M(wave(-1.));for(int n=1;n<=336;n++)L(wave(n/168.-1.));
    L({x0+2300,side*2200});L({x0-2300,side*2200});fill(k);
    if(j==0||j==2){
      for(int i=0;i<12;i++){
        double center=-1.12+ff(.2714*i+.074*u+j*.21+.000198*x0)*2.24;
        double d=.035+.183*rnd(i*318+57*j);
        auto rim=[&](double t){
          V n=wave(center+d*t);
          return n+V{0,side*(-15.+26*sin(.51*u+2.9*t+i)+27*cos(.59*n.x*.022-.83*u))};
        };
        lens(i%3==1?(j?cyan:blue):j?blue:bone,rim,-1.,1.,4.+12*rnd(i*577+21),.76+1.31*rnd(i*173),42);
        for(int n=0;n<4;n++){
          V p=rim(.841+.069*n);
          p.y-=side*(13.+10*n)*(.56+.48*cos(4*i+n+u*1.43));
          pearl(p,{1.,-.42*side},(2.+4*rnd(i*733+n+219*j)),1.71,j?cyan:i%3?blue:bone);
        }
      }
    }
 }
 pop();
}
// A crooked stalk has a little spiral of young leaves. The hinge is attached
// to the stem, but the leaf tip responds later to the passing wave.
void pinna(V p,V v,double k,double length,C base,C tip,double phase){
 V normal=v.perp();
 auto f=[&](double q){return p+v*(length*q)+normal*(length*(k*q*(1.-q)+.074*q*q*sin(phase-5.6*q)));};
 double w=.154*length;
 auto strip=[&](C color,double a,double b,double lo,double hi){
    auto side=[&](double v,double dir){
      double u=mix(a,b,v);
      return f(u)+normal*(w*dir*taper(v,.85));
    };
    band(color,[&](double v){return side(v,lo);},[&](double v){return side(v,hi);},18);
 };
 strip(base,0,1,-1,1);strip(tip,.072,1.02,-.09,.97);
 if(length>31)strip(base,.24,.84,.09,.54);
}
void rushes(const Glide& c){
  double u=c.t,dep=1.38;
  double roll=S(.71,2.46,u),crest=S(13.85,15.34,u);
  if(roll<.001)return;
  save();through(c,dep);
  for(int i=-5;i<48;i++){
    int k=i*913+134;
    double x=285*i+92.*cos(i*2.7);
    if(abs(x-c.centre.x*dep)>2774.)continue;
    double area=S(2289,5184,x)*S(7862,5586,x);
    double h=(255+226*rnd(k))*roll*(.9+.25*crest);
    double height=629.-182.*area-164.*crest+91.*sin(x*.0025+1.6*u)+84*cos(x*.001);
    double kick=sin(u*1.57+x*.0071);
    V root={x,height+745};
    for(int j=0;j<3;j++){
       int l=k+j*17;
       double off=(j-1)*.17;
       double len=533+h*(1.-.45*abs(j-1))*(.8+.4*rnd(l+3));
       V end=root+V{(163.+237*rnd(l+1))*kick+len*off,-len};
       double wave=.86*u+x*.002+j*.57;
       double sw=51+87*rnd(l+14);
       auto line=[&](double v){
         return mix(root,end,v)+V{sw*sin(6.*v+wave)*taper(v),53*sin(2.7+wave)*v};
       };
       C col= j==1?ink:i%4==1?blue:cyan;
       C rib= j==1?blue:i%4==1?cyan:ink;
       double w=(39+51*rnd(l+4))*roll;
       auto W=[&](double s){return pow(s,.36)*(1.-s)*2.116*w;};
       stroke(col,line,W,66);
       auto slant=[&](double q){return line(q)+V{.48*W(q),0};};
       lens(rib,slant,.07,.971,.19*w,1.12,56);
       lens(col,slant,.08,.89,.093*w,.83,54);
       lens(rib,[&](double q){return line(q)+V{-.33*w*taper(q),0.};},.31,.984,.257*w,.83,44);
       for(int n=0;n<3;n++){
          double a=.94+.026*n;
          V p=line(a);
          pearl(p+V{22+25*cos(wave+n),0},line(a+.02)-line(a),(2+6*rnd(l+36+n))*roll,1.1+1.88*n,rib);
       }
    }
  }
  pop();
}

// Contact is solved locally at the blade edge. Hinge recoil arrives later in the outer veins.
void plant(const Glide& c,int i){
 Stem s=stems[i];
 double age=c.t-s.at,side=s.side;
 if(i==0&&age< -1.167)return;
 if(age< -1.42)return;
 V tip=track(s.at,route);
 double phase=rnd(i*81+11)*tau+c.t*1.516;
 bool major=i==0||s.at==9.6;
 // Only the first leaf leads the attack by six frames. Resolve into
 // the original spread and keep the attack, pollen and later picks intact.
 double leafAge=age+(i==0?.100*(1.-S(.00,.466,age)):0.);
 double sprout=major?S(-.069,.406,leafAge):S(-.83,-.019,age);
 double alive=i==0?1.:S(-1.38,-.33,age);
 double reach=i==0?.30*S(-1.167,.03,age)+.70*S(-.34,.477,age):1.;
 double bend=G(age,.038,age<.03?.08:.29);
 double tension=sin(age*9.8)*exp(-max(0.,age)*2.8)*S(-.049,.141,age);
 double h=s.H*sprout*(1+.044*sin(phase)-.15*bend+.1*tension);
 double pitch=s.tilt+.191*sin(phase*.782)+.29*tension+.024*pick(c.t-.017*sin(i));
 double fan=s.span*(.18+.82*S(major?-.011:-.38,major?.52:.226,leafAge))*(.925+.14*sin(phase+.35)+.21*tension);
 V top=tip+V{(.013*major+.069*sin(phase))*s.H,side*(major?11.:(.93*s.H+32.))};
 // The seed is drawn at c.look. In world space this is the camera
 // centre, which is moving even before the first pick (spline tangent).
 double release=i==0?S(.003,.252,age):1.;
 if(i==0)top=mix(c.centre,top,release);
 Blade f{fan,.17*cos(phase),.36*cos(phase+.472)+.25*tension,sin(phase*.722),phase,-.052+.122*sin(i*2.7),i*173};
 if(!major){
   double phaseFacing=pitch+(side<0?pi:0.);
   V match=tip+V{0,side*(17./c.z+2.)}-f.point(-.164,1.).rot(phaseFacing)*h;
   top=mix(top,match,G(age,0.,.245));
 }
 V root=top+V{s.H*(.31*sin(i*1.31)-.96*s.tilt),side*1680.};
 V a=root+V{185*cos(phase+.61),-side*890.},b=top+V{-s.H*(sin(pitch)*1.314+.3*cos(phase)),side*(363.-119*sin(phase))};
 V bud=bez(root,a,b,top,alive);
 double stem=(i==0?.213+.787*S(.01,.41,age):1.);
 V test=c.screen(bud);
 if(abs(test.x-800)>800+c.z*(s.H*1.36+840)||abs(test.y-450)>450+c.z*(s.H*1.34+1400))return;
 C main=s.style==0?blue:s.style==1?ink:s.style==2?cyan:blue;
 C lip=s.style==0?cyan:s.style==1?cyan:s.style==2?blue:ink;
 C edge=s.style==2?ink:bone;
 // On the first pick the stem grows downwards from the seed.
 auto stalk=[&](double v){
    V p=bez(root,a,b,top,(1.-(1.-v)*reach)*alive);
    if(release>=1.)return p;
    // The tangent at the seed stays plumb in screen space. Only the
    // lower portion is free to bend until the leaf takes the seed.
    V local=(p-top).rot(c.angle);
    local.x*=mix(S(49.,237.,local.y*c.z),1.,release);
    return top+local.rot(-c.angle);
 };
 auto offset=[&](double q,double k){return stalk(q)+(stalk(q+.002)-stalk(q-.002)).unit().perp()*(k*s.H*(.065-.045*q)*alive*stem);};
 band(main,[&](double v){return offset(v,-1);},[&](double v){return offset(v,1);},52);
 lens(lip,[&](double v){return offset(v,.58);},.16,1.,.011*s.H*alive*stem,.92,30);
 ball(bud,s.H*.022*alive*stem,main);
 if(i==0 && age<.22){
    for(int j=0;j<3;j++){
       double z=(age+.57-.153*j)/.48;
       if(z<0.||z>1.)continue;
       double r=4.8*taper(z,.61);
       double v=.986-.83*z;
       V p=stalk(v);
       pearl(p,stalk(v-.06)-p,r,1.92,j==1?blue:cyan);
       for(double sign:{1.,-1.}){
         V w=stalk(v+.11)+V{28.*sign*taper(z,.73),0.};
         pearl(w,{sign*.71,1},r*.48,1.73,blue);
       }
    }
 }
 if(i!=0||age>.49)for(int j=0;j<4;j++){
   double q=.62+.089*j;
   V p=stalk(q),v=(stalk(q+.003)-stalk(q-.003)).unit();
   int sign=j%2?1:-1;
   double len=(.25+.32*rnd(j+151*i))*min(326.,s.H)*S(i?-.86:.49,i?-.03:1.0,age);
   if(len<1.)continue;
   double part=phase-.53*j;
   pinna(p,v.rot(sign*(.79+.41*cos(part))),-.57*sign,len,main,lip,part);
 }
 if(h<1. || abs(test.x-800)>800+c.z*h*1.76 || abs(test.y-450)>450+c.z*h*1.76)return;
 for(int j=0;j<2;j++){
    double dir=j==0?1:-1;
    double spread=dir*(.76+.27*cos(phase*1.04+.44));
    V tangent=unit(pitch-pi*.5+(side<0?pi:0.));
    double k=.41*h;
    V p2=bud+tangent.rot(spread*1.57)*k;
    V p3=p2+tangent.rot(spread*1.83)*(.47*h);
    auto ribbon=[&](double a){return bez(bud,bud+tangent*(.13*h),p2,p3,a);};
    lens(main,ribbon,0.,1.,.021*h,.52,26);
    double swell=1.+.2*sin(phase*1.21+dir);
    if(i%3==1) pinna(ribbon(.17),tangent.rot(spread*1.45),.47*dir,.54*h*swell,lip,main,phase+dir);
    else{
      pearl(p3,ribbon(1.)-ribbon(.965),.029*h*swell,2.13,lip);
      pearl(p3+tangent.rot(spread*1.83)*(.086*h),ribbon(1.)-ribbon(.965),.013*h*swell,1.61,main);
    }
 }
 save();tr(bud);turn(pitch+(side<0?pi:0.));sc(h);
 f.shape(main,lip,edge,s.style!=1,int(6+s.span*4));
 pop();
}
// A shower of winged seeds comes free from the meadow and rides the same
// eddy as the red seed. Each travels on a separate, gently folding blade.
void pods(const Glide& c){
 if(c.t<13.5)return;
 for(int j=0;j<35;j++){
   int n=195*j+173;
   double age=c.t-(13.784+.15*(j-j/8));
   double dt=age/(1.97+1.76*rnd(n+1));
   if(dt<0.||dt>=1.)continue;
   double emission=c.t-age;

   double sign=j%3?1:-1;
   double B=age*.83+j;
   double phase=2*pi*dt+.39*cos(j)-.42;
   double radius=182.+262*rnd(n+5);
   auto F=[&](double z){
      V p=track(emission+z*.83,route);
      return p+V{(.63*sin(phase)+.86*sign)*radius,(-.34+.46*cos(.73*phase))*radius+53*sin(B)}*S(0.,1.6,z)+V{(.42+.57*rnd(n+3))*z*217.,-z*z*36.};
   };
   V p=F(age);
   double a=sin(B*2.11)*1.132+.82*sign;
   double l=(38+131*pow(rnd(n+8),1.62))*taper(dt,.82);
   double width=sin(phase*1.42+j);
   if(l<1.)continue;
   V surface=c.screen(p);
   if(abs(surface.x-800)>800+l*c.z*1.35+460||abs(surface.y-450)>450+l*c.z*1.35+460)continue;
   V x=unit(a),y=x.perp();
   auto sliver=[&](double v,double w){
      double k=sin(pi*v);
      return p+x*(l*v)+y*(l*(k*(.19*cos(B*.78+3.*v)+width*w*pow(v,.63))+.31*sq(v)));
   };
   auto leaf=[&](C color,double left,double right){
      band(color,[&](double u){return sliver(u,left);},[&](double u){return sliver(u,right);},28);
   };
   C col=j%3==0?cyan:j%5==1?ink:blue;
   leaf(col,-.33,.33);leaf(j%3==0?blue:cyan,.09,.31);
   for(int i=0;i<2;i++){
      double a=.46+.27*i;
      V tip=sliver(a,-.112);
      V v=sliver(a+.01,-.112)-tip;
      ellipse(tip,.097*l*min(abs(width)*4.,1.),(.062-.018*i)*abs(width)*l,atan2(v.y,v.x),bone);
   }
   if(j%3==0)lens(blue,F,.33*age,age,1.51*taper(dt),.59,27);
 }
}

// During the final contraction of the lens, draw this very same blade
// underneath it. The seed is already at the tip when the glass clears.
void firstStem(double t,V at){
 Glide shot(t-zero);
 shot.look=at;
 save();shot.use();plant(shot,0);pop();
}
void draw(double t){
 double u=t-zero;
 Glide shot(u);
 clear(bone);
 if(u<=-1.167)return;
 breeze(shot);
 shelf(shot,true);
 shelf(shot,false);
 save();shot.use();
 for(int i=int(size(stems))-1;i>=0;i--)plant(shot,i);
 pods(shot);
 pop();
 rushes(shot);
 save();shot.use();
 pluck(shot);
 pop();
}
}
