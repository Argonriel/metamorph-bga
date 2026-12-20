 // A single swept tip, attached until its silhouette has already folded flat.
 void flare()const{
  double f=S(62.61,64.33,t)*S(68.22,66.34,t);
  if(f<.001)return;
  V root=P(.884,.63),base=P(.8,.08);
  V dir=unit(angle-.19+.24*cos(phase-5.71));
  V n=dir.perp();
  V crest=P(.935,.25)-n*(L0*(.117+.025*cos(phase))*f)-dir*(L0*.074*f);
  V a=P(.855,.31);
  V b=mix(P(.982,.53),P(.991,.37),f);
  V c=mix(a,crest,f);
  V off=n*(L0*f);
  M(base);
  B(P(.919,.01),c+dir*(L0*f*.056)+off*.049,c);
  B(c-dir*(L0*f*.043)+off*.02,b+dir*(L0*f*.026)-off*.01,b);
  L(root);fill(blue);
  M(base);
  B(P(.919,.01),c+dir*(L0*f*.056)+off*.049,c);
  B(c+off*.087,root,base);fill(cyan);
 }
 // Parallel currents respond to the same lift as the main sheet. The leading
 // edge crosses the submerged belly while the back is still arching clear.
 void tide(bool fore)const{
  double show=S(58.37,60.64,t)*S(73.12,70.56,t);
  if(show<.001)return;
  for(int j=fore?3:0;j<(fore?6:3);j++){
    if(j==2||j==5)continue;
    double h=j%3, offset=fore?99.+118*h:-2.+81*h;
    double k=fore?1.2:.74;
    double freq=1.07+.083*j;
    double lineAngle=fore?.21*sin(dt*.94):.12*sin(dt*.97);
    auto f=[&](double u){
      double x=800+2550*(.5-u);
      double crest=sin((10.32+.27*h)*u+dt*freq+.86*j);
      double h0=522+offset+52.*sin(dt*.91+j*3.12)+(.07*x-56.)*cos(.72*dt+j*.34);
      double a=h0+(75+8*j)*crest+26*cos(20*u-1.51*dt+j*.84);
      double dip=(fore?123:174)*whale+(fore?-19.:29.)*G(t,67.66,.66)+77*slide;
      a+=dip+32*G(t,64.67,1.18);
      return V{x,a};
    };
    double m=.45+.55*sq(sin(dt*.97+j*.86));
    double size=(j==3?24.:j==0?42.:j==1?26.:j==4?34.:13.)*m*show*(.86+.29*song)*S(72.09-.23*h,70.31-.21*h,t);
    size*=1.-extent()*(fore?.37:.81);
    if(fore)size*=.92-.36*whale;
    size*=1.-.34*G(t,69.1,1.6);
    if(size<.22)continue;
    double mid=.5+.29*cos(dt*.89+j*2.64);
    double r=.28+.235*sq(sin(dt*1.12+.62*j));
    int color=j==0||j==4?blue:cyan;
    if(!fore&&j==0){
     lens(ink,f,mid-r,mid+r,size*1.29,.92,169);
    }
    if(fore)lens(ink,f,mid-r,mid+r,size*1.15,.92,153);
    lens(color,f,mid-r,mid+r,size,.92,164);
    auto edge=[&](double u){return f(u)+V{0,-size*(.89+.16*sin(u*12+dt))};};
    lens(j==3||j==1?bone:j%2?blue:cyan,edge,mid-.77*r,mid+.29*r,size*.19,.67,104);
    if(j%2==0)lens(ink,f,mid-.09*r,mid+.86*r,size*.44,1.62,88);
    for(int i=0;i<6;i++){
      double u=mid-.64*r+.14*i*r;
      V w=edge(u);
      w.y-=(7+17*rnd(27*i+19*j))*show;
      pearl(w,edge(u-.004)-edge(u),size*(.065+.172*rnd(i*19+j)),1.42+1.38*rnd(194*i+j),i==0?bone:color);
    }
  }
 }
 void trim()const{
   if(birth<.0001||flush>.9999)return;
   double fade=birth*(1.-flush)*(1.-extent());
   for(int j=0;j<6;j++){
     double shift=.5+.243*cos(t*1.34+.864*j);
     double rad=.207+.092*sin(t*1.21+j);
     double u0=max(0.,shift-rad),u1=min(1.,shift+rad);
     double side=j%2?1:-1;
     auto f=[&](double a){
       double u=mix(u0,u1,a);
       double gap=fade*(16.+7.*j+16*sin(u*12+dt*1.89+j*.71))*(.74+.43*roll);
       return P(u,(j%2?1.:0.))+Nrm(u)*(side*gap);
     };
     double w=(j==1?4.3:j==2?3.3:1.9)*fade*(.94+.44*song)*(.83+.59*roll-.42*whale);
     lens(j==0?bone:j%3==1?cyan:blue,f,0.,1.,w,.72+.09*j,129);
     for(int n=0;n<6;++n){
       double u=ff(.42*dt+.041*n+.269*j);
       V v=f(u+.001)-f(u);
       pearl(f(u),v,w*(.62+1.19*rnd(257*n+j))*taper(u,.42),1.37,n==3?bone:n%2?blue:cyan);
     }
   }
   // Three gestures of spray over the crest, linked to the high calls.
   int id=0;
   for(double at:{61.21,62.43,66.56,67.17,70.855,71.45,74.36}){
    id++;
    if(id==6)continue; // let the rising stroke carry through the old 71.45 s accent
    double age=t-at;
    if(age<.0||age>1.47)continue;
    double loc=(id==1?.54:id==2?.411:id==3?.306:id==4?.227:id==5?.46:id==6?.628:.39);
    for(int n=0;n<(id==3?45:23);n++){
     int h=id*517+n*7;
     double u=(age-.078*rnd(h))/(.56+.81*rnd(h+1));if(u<=0.||u>=1.)continue;
     double s=sat(loc+(rnd(h+2)-.5)*(.046+.24*u)+.11*u);
     double reach=(id==3?213.:129.)*(.28+.72*rnd(h+3));
     double size=(1.-extent())*(1.98+7.21*sq(rnd(h+4)))*taper(u,.53);
     V v=Nrm(s);
     V q=P(s,.04)-v*(reach*4*u*(1.-u));
     pearl(q,v.perp()*.49-v*(1.-2*u),size,1.21+1.9*sq(1.-u),n%5==0?bone:n%2?blue:cyan);
    }
   }
 }
