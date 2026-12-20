 // Two ink plates. Holes are rounded within a shared Voronoi tiling and then
 // mapped by a composition of shears, which preserves neighbourhoods.
 struct CellData{
   V x;VV ring;double k;
 };
 struct Plate{
   vector<CellData> cells;
   Plate(){
     VV points;
     for(int j=-10;j<=10;j++)for(int i=-11;i<=11;i++){
       int k=i*31+j*870;
       V point={i*268.+(j%2?128.:0)+182.*(rnd(k)-.5),j*227.+161.*(rnd(k+13)-.5)};
       points.push_back(point);
       if(rnd(k+9)<.22)points.push_back(point+unit(rnd(k+3)*tau)*96.);
     }
     int j=0;for(auto p:points){
       if(abs(p.x)>2490||abs(p.y)>1940)continue;
       VV cell={{-530,-530},{530,-530},{530,530},{-530,530}};
       for(auto q:points){
         V d=q-p;double f=d.sq()*.5;if(f<.01||f>210000)continue;
         VV clip;V x=cell.back();double a=dot(d,x)-f;
         for(V y:cell){
           double b=dot(d,y)-f;
           if((a<0)!=(b<0))clip.push_back(mix(x,y,a/(a-b)));
           if(b<0)clip.push_back(y);x=y;a=b;
         }
         cell.swap(clip);
       }
       V mean{};for(auto u:cell)mean=mean+u*(1./cell.size());
       for(auto &u:cell)u=u-mean;
       cells.push_back({p+mean,cell,tau*rnd(291*j++)});
     }
   }
 };
 double gate()const{
    return S(176.74,177.65,t)*S(187.52,186.52,t);
 }
 void exterior(int cut)const{
    double q=gate();double r=(1571+85*m.kick)*pow(q,2.48);
    auto F=[&](double a){
       double w=1.+.15*sin(5*a-2.7*d)+.045*sin(11*a+2.9*d);
       return pivot+unit(a)*(r*w);
    };
    if(cut<0){orbitPath(F,252);clip();}
    else if(cut){
      cairo_set_fill_rule(g,1);
      M({-10,-10});L({1610,-10});L({1610,910});L({-10,910});closep();
      orbitPath(F,252);clip();
    }else {
      for(int j=0;j<7;j++)lens(j%3?cyan:blue,F,j*tau/7,j*tau/7+.95,39*taper(q,.63),.7,52);
    }
 }
 void web()const{
   static const Plate plate;
   double a=t-177.6;
   static const Mark<double> zoom[]={{-.87,1.78},{.02,1.17},{.94,.86},{2.4,1.2},{3.57,1.61},{4.5,.94},{5.45,1.23},{6.51,.88},{7.2,1.076},{8.52,1.72},{9.42,1.22},{10.2,.91}};
   double ratio=track(a,zoom)*(1.+.066*m.kick);
   double accel=.71*S(179.56,180.18,t)-.39*S(180.66,181.35,t)+.64*S(182.07,183.31,t);
   double theta=-.14+.36*sin(1.18*a)+.13*m.travel+accel;
   double spike=.4+.28*sin(1.93*a)+.16*m.snap;
   double k=S(181.27,182.51,t)*S(186.89,185.81,t);
   double stretch=1.+.86*spike+1.11*G(t,181.34,.69);
   double origin=359*sin(a*.968)+164*cos(a*1.82)+128*accel;
   struct Piece{ VV poly;V c;double phase;};
   vector<Piece> paths[2];
   for(int l=0;l<2;l++){
     double ang=(l?-.17:.21)*a+theta;
     double z=ratio*(l?1.:.96);
     double sy=.93+.09*cos(a*1.75+l);
     V center=MID+(pivot-MID)*.56;
     V x0={origin+117*sin(a*2.1+l*2.2),207*cos(a*.71)+142*l*sin(a*.72)};
     auto warp=[&](V p){
       p=p-x0;
       p.x+=123*sin(.0056*p.y-a*1.78+.61*l)+63*cos(.0092*p.y+2.1*a);
       p.y+=128*sin(.0043*p.x+.73*l+2.35*a)+57*cos(.0074*p.x-1.46*a);
       p.x+=147*sin(.0039*p.y+1.12*a);
       p=V{p.x*stretch,p.y*sy};
       double r=p.len();
       double turn=ang+(.54+.76*G(t,182.02,.7)+.081*m.kick)*G(r,0.,560.);
       V local=center+p.rot(turn)*z-pivot;
       double q=local.len();
       return pivot+local.rot(k*(2.94*G(q,0.,444.+60.*cos(2.*a))+.71*G(q,0.,876.)));
     };
     for(auto &c:plate.cells){
       V loc=warp(c.x);
       if((c.x-x0).sq()>4.6e6||abs(loc.x-800)>800+566*stretch*z||abs(loc.y-450)>450+548*stretch*z)continue;
       double beta=c.k+.003*c.x.y;
       double open=.91+.047*sin(beta+.7*a+.36*l)+.018*cos(3.6*a-2*beta);
       double curve=.36+.126*cos(a*1.47+beta)-.14*spike;
       double pulse=G(ff((a-.11*beta)/1.2),.5,.163);
       open-=l?(.055+.173*pulse)*(.81+.39*m.fast):.07*m.snap;
       if(!l)open+=.011;
       VV path;int n=int(c.ring.size());path.reserve(n*26);
       for(int i=0;i<n;i++){
         V v=c.ring[i],prev=c.ring[(i+n-1)%n],next=c.ring[(i+1)%n];
         V from=mix(v,prev,curve),to=mix(v,next,curve),end=mix(next,v,curve);
         for(int j=0;j<12;j++){
           double u=j/12.;
           V p=mix(mix(from,v,u),mix(v,to,u),u);
           path.push_back(warp(c.x+p*open));
         }
         for(int j=0;j<14;j++)path.push_back(warp(c.x+mix(to,end,j/14.)*open));
       }
       paths[l].push_back({move(path),loc,beta});
     }
   }
   auto print=[&](C bg,C rear,C face,C light){
     clear(bg);
     for(int l=0;l<2;l++){
       save();cairo_set_fill_rule(g,1);
       M({-4,-4});L({1604,-4});L({1604,904});L({-4,904});closep();
       for(auto &f:paths[l]){path(f.poly);closep();}
       fill(l?face:rear);pop();
       if(!l)continue;
       for(auto &f:paths[l]){
         auto &v=f.poly;int n=v.size();
         double q=ff(.091*f.phase+.24*a);
         auto edge=[&](double u){
            double u1=ff(u+q)*n;int i=int(u1);
            return mix(v[i%n],v[(i+1)%n],u1-i);
         };
         double w=(1.67+1.32*sin(3*a+f.phase)+1.11*m.snap)*ratio;
         lens(light,edge,.0,.266,w,.87,23);
         if(f.phase>3.1){
            for(int i=0;i<3;i++){
              V p=mix(edge(.343+i*.056),f.c,.135);
              pearl(p,edge(.38+i*.056)-p,w*(1.-.26*i),1.57,light);
            }
         }
       }
     }
   };
   print(ink,blue,cyan,bone);
   // The wavefront and both ink layers turn in the same current.
   // Draw only the area over which the pigments have been exchanged.
   if(k>.00001){
     const double b=t-182.4;
     const double on=S(181.27,182.53,t),off=S(185.81,186.89,t);
     const double bearing=1.57+.84*b+.17*m.travel+.28*sin(1.62*b)+1.05*off;
     const double pitch=1.26+.063*cos(1.82*b);
     const double radius=1031.+124*cos(b*1.61)+71*m.kick;
     const double end=1.-pow(1.-on,1.4),start=.93*pow(off,1.6);
     auto spin=[&](double v,double side){
       double u=mix(start,end,v);
       double r=14.+radius*pow(u,1.18);
       double a=bearing-tau*pitch*u+.082*sin(7*u+b*2.3);
       double wid=min(.92*r,158.+16.*cos(1.91*b)+26.*m.snap);
       wid*=taper(v,.43)*(.958-.138*cos(9*u+b*1.6))*S(0.,.35,k);
       r+=side*wid;
       r*=1.+.082*sin(2*a+1.3*b)+.025*cos(5*a+b);
       V p=unit(a)*r;
       p.y*=.85+.092*sin(1.21*b);
       p.x+=.21*p.y*cos(1.27*b);
       return pivot+p;
     };
     save();
     M(spin(0.,-1.));
     for(int j=1;j<=356;j++)L(spin(j/356.,-1.));
     for(int j=355;j>=0;j--)L(spin(j/356.,1.));
     clip();print(bone,cyan,ink,blue);pop();
   }
 }
