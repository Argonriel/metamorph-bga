// 02. Liquid foam. Convex power cells rounded continuously in their radial gauge.
// The sites breathe independently. They are advected together after the interfaces form.
struct Bubble{V p;double r;};
const Bubble sites[]={
 {{1030,450},365},{{278,810},294},{{334,274},178},{{1380,1025},274},{{920,-171},256},
 {{-170,286},201},{{1660,330},188},{{1540,686},153},{{719,925},121},{{1430,20},134},
 {{340,-120},142},{{622,54},101},{{76,-55},86},{{64,176},78},{{107,413},86},
 {{-30,521},85},{{153,560},56},{{344,539},60},{{500,455},86},{{520,165},58},
 {{622,720},65},{{528,610},58},{{548,813},51},{{-135,1050},137},{{131,1210},104},
 {{929,982},80},{{1110,925},81},{{1030,1136},62},{{1321,832},81},{{1358,736},42},
 {{1511,426},54},{{1460,254},77},{{1562,86},49},{{1860,700},99},{{1657,921},89},
 {{1252,5},58},{{1179,-130},62},{{139,48},39},{{558,339},44},{{572,550},27},
 {{1830,50},67},{{-242,-136},120},{{-224,778},101},{{656,-225},45},{{800,1244},129},
 {{55,1082},35},{{540,1145},55},{{633,1202},48},{{1042,1190},71},
 {{824,-340},137},{{1350,-295},155},{{1734,-77},98},{{0,748},50},
 {{36,-236},92},{{478,-319},107},{{1313,1290},105},{{1499,1241},100},
 {{1732,1099},94},{{1850,525},47},{{1830,263},72},{{1425,150},54}
};
struct Foam {
 double t,on,charge,blast,diving,spin,open,branch;
 vector<Bubble> b;
 vector<vector<V>> planes;
 V pivot={820,472},hub;
 Foam(double T):t(T){
   on=impact(t,.17,.064);
   charge=S(3.25,5.48,t);
   blast=S(4.61,5.89,t);
   diving=S(9.055,11.451,t);
   open=S(2.1,3.56,t);
   // Pinch, reunite, pause, then cleave again on a different axis.
   branch=2*(S(5.915,7.075,t)-S(7.18,8.21,t)+S(8.44,9.35,t));
   spin=(.58*sin(1.98*t-.05)+.087*sin(6.25*t)+.35*S(4.19,5.21,t))*(1.-.81*S(4.63,5.68,t));
   for(int i=0;i<int(size(sites));i++){
    auto a=sites[i];double j=1.52*t+4*i;
    double s=i==0?16:15+.12*a.r;
    a.p=a.p+V{cos(j)+.42*sin(1.63*j+2*i),sin(j*.82)-.3*cos(2.65*j)}*s;
    a.r*=1.+(.12+.081*on)*sin(2.3*t+i*8.92)*(i==0?.47:1.);
    if(i==0)a.r*=.87+.063*S(4.68,5.97,t)+.049*G(t,7.64,.53)+.072*diving;
    if(i==2||i==1)a.r*=1+.2*G(t,8.83,.38);
    b.push_back(a);
   }
   for(int i=0;i<30;i++){
     double a=tau*(i+.32*sin(i*3.17))/30.;
     V pt=unit(a)*(1260+153*rnd(74+i)+35*sin(t*2.3+5*i));
     b.push_back({pivot+V{pt.x,pt.y*.882},107.+122*rnd(i+45)});
   }
   for(int i=0;i<(int)b.size();i++){
    vector<V> edges;
    for(int j=0;j<(int)b.size();j++)if(i!=j){
       V d=b[j].p-b[i].p;
       double d2=d.sq(),height=clamp(.5*(d2+sq(b[i].r)-sq(b[j].r))/d2,.045,.955);
       edges.push_back(d/(d2*height));
    }
    planes.push_back(edges);
   }
   hub=flowBase(b[0].p+offset(0,bead(),strength(0)));
 }
 double R(int i,V n)const{
   double q=0;
   for(V ed:planes[i]){double d=max(0.,dot(ed,n)); double s=d*d;q+=s*s;}
   return min(i>=int(size(sites))?480.:770.,1.073/sqrt(sqrt(q+1.e-22)));
 }
 V flowBase(V p)const{
    double calm=S(4.89,6.12,t)*S(10.38,9.2,t), a=t*3.2, x=p.x, y=p.y;
    double xx=x+57*sin(.006*y-a*.78)+17*sin(.009*x+.009*y-a)+18*sin(x*.004+t*4.8);
    double yy=y+52*sin(.006*x-a*.68)+14*cos(.008*x-.01*y-a)+29*cos(y*.005+t*3.4);
    V q=mix(V{xx,yy},p,.32*calm)-pivot;
    // Unequal travelling shears advect the seams as well as the cells.
    double vy=q.y+calm*(47.*sin(.004*q.x+3.11*t)+24.*cos(.0062*q.x-3.72*t));
    q.x+=calm*(59.*cos(.00391*vy-3.04*t)+26.*sin(.00723*vy+3.52*t));
    q.y=vy;
    double norm=q.sq()/1000000.;
    double twist=(1-blast)*(.33*sin(t*2.62)+.24)*min(1.43,norm)+.108*cos(2.48*t+.43*norm)*blast;
    return q.rot(twist)*(1.+(.16-.27*min(1.38,norm))*(1.-blast));
 }
 // Every opening and every separating wall follows the same spiral.
 // Material near the seed travels farther along the angular coordinate.
 V drain(V d)const{
    double r=d.len();
    double theta=4.55*diving*(log(1.+r*.00276)-1.298)-1.34*S(10.03,11.88,t);
    double shrink=1.-.25*S(9.64,11.67,t)*exp(-.00135*r);
    return hub+d.rot(theta)*shrink;
 }
 V flow(V p)const{
    V q=flowBase(p);
    return t<=9.055?q:drain(q-hub);
 }
 // Radial rifts start at different distances and follow the moving mesh.
 // The two banks roll up into narrow threads. Pass 0 lays down the moving
 // edges. Pass 1 opens the gaps between them, revealing the same current.
 void shear(int pass){
    if(t<=9.74)return;
    const double edge[]={-.328,.14,1.55,2.056,2.86,4.5,5.13,tau-.328};
    for(int j=0;j<7;j++){
      double start=9.82+.162*sin(j*2.17)+.117*rnd(810+j);
      double finish=11.101+.187*sin(3.2+j*1.4);
      if(t<start)continue;
      auto point=[&](double u,double side,double extra){
        double r=1478.*u;
        double lead=.248*u+.117*cos(7.3*u+1.142*j);
        double open=S(start+lead,finish+lead,t);
        double lo=edge[j],hi=edge[j+1];
        double mid=mix(lo,hi,.54+.115*cos(3.63*u+3.069*t+j*1.425));
        double s=mix(mid,side<0?lo:hi,open*(1.009+.011*open));
        s+=.175*sin(3.22*u+1.13*t)+.081*sin(6.32*u-2.72*t)+.061*cos(j*2.98+u*6.3)*taper(open);
        double bevel=.099*taper(pow(u,.73))*(1.31+.473*cos(9.6*u+3.12*t+1.95*j))*taper(open,1.13);
        return drain(unit(s+bevel*extra)*r);
      };
      if(!pass){
         auto paint=[&](C c,double q,double a,double b){
           band(c,[&](double u){return point(u,q,q*a);},[&](double u){return point(u,q,q*b);},236);};
         if(j!=0&&j!=3)paint(blue,-1,-.03,.78);
         if(j==1||j==3||j==5)paint(bone,-1,.024,.197);
         if(j==6||j==2)paint(blue,1,-.03,.391);
      }else{
         carve(true);
         band(ink,[&](double u){return point(u,-1.,0.);},[&](double u){return point(u,1.,0.);},285);
         carve(false);
      }
    }
 }
 double phase(int i)const{
    if(!i)return branch;
    auto split=[&](double a,double b,double d=.325){return 2.*(S(a-d,a+d,t)-S(b-d,b+d,t));};
    switch(i){
      case 1:return split(5.07,5.78)+split(8.38,9.565,.38);
      case 2:return split(7.24,7.935,.309);
      case 3:return split(5.675,6.792,.42)+split(8.03,9.23,.371);
      case 4:return split(4.895,5.965,.402)+split(7.095,8.229,.43);
      case 5:return split(6.8,8.8);
      case 6:return split(7.07,7.84,.318);
      case 7:return split(7.46,8.291,.313);
      case 8:return split(5.43,6.16,.291)+split(8.899,9.834);
      case 9:return split(7.725,8.645);
      case 10:return split(5.765,6.673,.281);
      case 11:return split(4.671,5.389,.277)+split(7.944,8.548,.253);
      case 14:return split(5.411,6.495,.27);
      case 16:return split(6.87,7.546,.283);
      case 18:return split(7.54,8.636,.297);
      case 20:return split(5.49,6.224,.22);
      case 28:return split(8.131,8.835,.241);
      case 30:return split(5.535,6.243,.241)+split(8.354,9.272,.29);
      case 33:return split(6.267,7.423,.28);
      case 34:return split(5.01,6.681,.33)+split(7.98,8.75);
      case 35:return split(6.476,7.349,.28);
    }
    return 0.;
 }
 double strength(int i)const{
   double r=i<size(sites)?sites[i].r:183;
   double a=4.3*t+3.09*i;
   double size=(i==0?1.015:r>139?.971:.892)+(.018+.014*on)*sin(a);
   double birth=r>125?1.41+.69*rnd(i+44):2.06+1.75*rnd(i*8+74);
   if(!i)birth=1.46;
   size*=S(birth,birth+.87+.63*rnd(i*3),t);
   size*=.941+.019*charge+.040*blast;
   size*=1.+(r>125?.137:.069)*S(4.48,2.03,t);
   // Under shear the rims draw into the spinning current.
   size*=1.+.149*S(9.93+.16*sin(i*2.4),11.59,t);
   if(r<100)size*=.71+.29*sm(.5+.72*sin(a*.87))-.14*on*sq(cos(a*.7));
   return size;
 }
 // Directional support of the original soft-edged cells. A shared map for
 // the outside lip and daughter lobes keeps the aperture inside its wall.
 V offset(int i,V v,double f)const{
    double len=v.len();
    if(len<1e-7)return {};
    V d=v/len;
    double R0=R(i,d);
    double a=atan2(d.y,d.x);
    double w=f*(1.+.013*sin(3*a+i+4*t)+.019*sin(a*2-i-2.02*t));
    // Ease the central coordinates toward a Euclidean disk.
    double rad=mix(min(b[i].r*.86,R0),R0,S(.12,.88,len));
    return v*(rad*w);
 }
 V uv(int i,V v,double f)const{return flow(b[i].p+offset(i,v,f));}
 double tilt(int i)const{
   if(!i)return -.26+.128*sin(2.18*t-1.)+1.36*S(8.09,8.57,t)+.29*diving;
   return 1.92*i+.59*cos(2.07*t+2.2*i)+.208*sin(3.425*t+5*i);
 }
 V bead()const{
    double h=S(.06,.985,branch);
    V q=mix(V{.18*cos(t*3.68),.23*sin(t*3.23)},V{.551+.043*cos(t*4.3),.079*sin(t*3.9)},h);
    return q.rot(tilt(0));
 }
 V focus()const{return hub;}
 // The narrow strip around each major opening is populated in membrane
 // space. Distances along the local rays limit the size of each pore.
 void fringe(){
   double fade=S(2.62,5.01,t)*S(10.75,9.89,t);
   if(fade<.0003)return;
   carve(true);
   struct Spot{V p;double w;};
   vector<Spot> used;
   vector<double> sizes;
   for(int i=0;i<b.size();i++)sizes.push_back(strength(i));
   for(int i=0;i<16;i++){
     auto main=b[i];int n=(i==0?36:(i<6?24:10));
     for(int j=0;j<n;j++){
       int k=i*772+j*19;
       double a=tau*(j+.54*rnd(k+47))/n+.13*cos(.79*t+3.79*i)+.39*i;
       if(sin(3*tau*j/n+2.03*i)+.4*cos(7*tau*j/n-i)<-.43&&rnd(k+12)<.66)continue;
       V e=unit(a);
       double edge=R(i,e)*sizes[i];
       double w=(.7+.4*sin(3.71*t+2.*k))*(12+26*rnd(k+12));
       V p=main.p+e*(edge+18+58*rnd(k+5)+14*cos(3.81*t+k));
       for(int m=0;m<b.size();m++){
          V d=p-b[m].p;
          if(d.sq()>sq(b[m].r*2.+170))continue;
          w=min(w,.86*(d.len()-R(m,d.unit())*sizes[m]*1.015)-6.);
          if(w<1.75)break;
       }
       for(const auto &v:used) if((v.p-p).sq()<9000.) w=min(w,(v.p-p).len()-v.w-8.);
       if(w<1.75)continue;
       used.push_back({p,w});
       w*=fade*(.79+.19*rnd(k+7))*(1.-.55*S(7.21,8.02,t)*int(!i));
       loop(ink,[&](double u){return flow(p+e*(w*.91*cos(u))+e.perp()*(w*1.15*sin(u)*(1+.19*cos(u))));},25);
     }
   }
   carve(false);
 }
 // Unlike a division inside a single cell, a fusion here exchanges a
 // wall between two independent sites. Match each lip to its own power
 // cell at the ends; the middle section is a single, C0 continuous path.
 struct Link {int a,b; double join,part,ease;};
 static constexpr Link links[]={
   { 6, 7,5.596,6.342,.35}, { 2,18,5.934,6.513,.299},
   {11,19,6.237,7.157,.31}, { 9,31,6.537,7.149,.263},
   { 1, 8,6.636,7.398,.382}, {20,21,6.876,7.636,.255},
   {28,29,7.096,7.581,.221}, {25,26,7.49,8.136,.277},
   {30,31,7.672,8.02,.156}, {14,15,7.83,8.511,.262},
   {17,21,8.25,8.95,.272}, { 2,10,8.661,9.363,.342},
   { 6, 7,8.916,9.807,.282}, {11,19,9.167,9.791,.312},
   {18,38,9.302,9.937,.27}, { 9,31,9.526,10.16,.28}
 };
 double together(Link c)const{
   return min(S(c.join-c.ease,c.join+c.ease,t),S(c.part+c.ease,c.part-c.ease,t));
 }
 void unite(Link c,double m)const{
    int i=c.a,j=c.b;
    V a=b[i].p, z=b[j].p, dir=(z-a).unit(), n=dir.perp();
    double wi=strength(i),wj=strength(j);
    V meet=(a+offset(i,dir,wi)+z+offset(j,dir*-1.,wj))*.5;
    double l=(a-meet).len()+R(i,dir*-1.)*wi,r=(z-meet).len()+R(j,dir)*wj;
    double hi=.5*(R(i,n)+R(i,n*-1.))*wi,hj=.5*(R(j,n)+R(j,n*-1.))*wj;
    double phi=2.-2.*m;
    double f=1.+pow(max(0.,phi-1),1.27);
    double blur=.055*sq(1.-f*.49)+.0004;
    double e=sqrt(max(0.,sq(sqrt(blur)+.156*(f-1.))-blur));
    double two=S(1.004,2.,phi),one=S(1.,.01,phi);
    auto map=[&](double x,double y){
      bool right=x>0;
      double bnd=right?r:l;
      double span=mix(hi,hj,sm(.5+.67*x));
      double bow=one*(1.-x*x)*.109*(hi+hj)*sin(4.39*t+i);
      V pt=meet+dir*(x*bnd*(1.-.07*one))+n*(bow+y*span*(.849+.034*one));
      if(two>0.){
        int id=right?j:i;
        double u=clamp((abs(x)-e)*2./(1.-e)-1.,-1.,1.);
        double v=copysign(sqrt(max(0.,1.-u*u)),y);
        V orig=b[id].p+offset(id,dir*(right?u:-u)+n*v,right?wj:wi);
        pt=mix(pt,orig,two);
      }
      return flow(pt);
    };
    carve(true);divideCell(map,phi,0.,0.,119,ink);carve(false);
 }
 // Fine ribs and pinholes fill only the wider junctions. All the
 // coordinates stay attached to the same moving cell.
 void pierce(){
   int n=b.size();
   vector<char> paired(n);
   for(auto c:links)if(together(c)>.0000001)paired[c.a]=paired[c.b]=1;
   for(int i=n-1;i>=0;i--){
     if(paired[i])continue;
     double w=strength(i),r=i<size(sites)?sites[i].r:183;if(w<.002)continue;
     double phi=phase(i),spin=tilt(i);
     int samples=i==0?360:r>140?170:80;
     if((r>=115||i%5==0)&&i<size(sites)) {
       for(int k=0;k<(i==0?3:1)&&phi<.73;k++){
         double mid=2.72*i+.93*t+k*2.1+.27*sin(t*3+2*i);
         double len=(i==0?.61:.92)+.24*cos(t*2+i+k);
         auto ray=[&](double u,double off){double a=mid+(2*u-1)*len;return uv(i,unit(a),w*(.981+off*taper(u,1.52)));};
         double touch=1.;
         for(auto c:links)if(c.a==i||c.b==i)touch*=S(c.join-c.ease,c.join-c.ease-.137,t)+S(c.part+c.ease,c.part+c.ease+.137,t);
         double h=touch*S(2.45,4.48,t)*S(10.99,9.7,t)*(.144+.04*sin(t*3.3+2*i))*(1.-S(.05,.72,phi));
         band(blue,[&](double u){return ray(u,h);},[&](double u){return ray(u,0);},66);
         if((i==0&&k==1)||i==1||i==2||i==7)band(bone,[&](double u){return ray(.42+.58*u,h-.014);},[&](double u){return ray(.42+.58*u,h-.014-.052*touch*S(2.45,4.48,t)*S(10.99,9.7,t)*sin(pi*u)*(1.-S(.05,.72,phi)));},48);
       }
     }
     carve(true);
     if(phi<=.0001)loop(ink,[&](double a){return uv(i,unit(a),w);},samples);
     else divideCell([&](double x,double y){
       double z=S(0,1.,phi);
       double ang= (i?.296:.174)*z*sin(1.98*t+3*i);
       V q=V{x,y*(1.-z*(.182+.051*sin(3.65*t+i)+.093*x))}.rot(ang*x);
       return uv(i,q.rot(spin),w);
     },phi,0.,(i?.101:.139)*S(1.,1.71,phi)*S(10.46,9.66,t),samples/2,ink);
     carve(false);
   }
   for(auto c:links)if(double m=together(c);m>.0000001)unite(c,m);
   fringe();
   // A handful of tiny air pockets travel up the new septum. When the wall
   // dissolves they retreat, leaving the large aperture completely open.
   double m=S(1.04,1.85,branch)*S(10.41,9.76,t);
   if(m>0){
     carve(true);
     for(int j=0;j<7;j++){
        double h=(j-3)*.193+.055*sin(4.5*t+.69*j);
        V q={.044*sin(4.83*t+j*.81),h};
        double w=m*(.016+.045*sq(sin(1.62*j+1.94*t)))*(.84+.19*cos(4.12*t+2.*j));
        loop(ink,[&](double u){return uv(0,(q+V{w*.82*cos(u),w*sin(u)}).rot(tilt(0)),strength(0));},34);
     }
     carve(false);
   }
 }
};
