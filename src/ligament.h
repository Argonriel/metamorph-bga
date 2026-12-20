 // The same parameterisation that carries the notes becomes a taut thread, then tears along its length.
 V tendon(double x){
  double wave=0;
  for(int j=0;j<6;j++){
    double d=t-snap[j];
    if(d>0)wave+=sin(5*x/256.+j+9*d)*exp(-7*d)*24;
  }
  double tight=G(t,56.405,.103);
  return at(x,hard*(32*sin(x*.007+.61)+wave+17*sin(.01*x-4.8*t))*(.53+.79*G(x,0,378))+tight*18*sin(x*.015));
 }
 void ligament(){
  double entry=S(35.91,36.86,t);
  double A=entry*(1.+.13*flick)*S(56.59,56.398,t);
  A*=1.-.93*S(41.45,42.65,t)*S(46.02,44.82,t);
  if(t<56.59){
   auto F=[&](double x,double v){return tendon(x)+V{0,v*span(x)*A}.rot(angle);};
   auto patch=[&](C pigment,double lo,double hi,double v,double w,double bias){
    auto P=[&](double u,double dir){return F(mix(lo,hi,u),v+w*dir*taper(pow(u,bias)));};
    band(pigment,[&](double u){return P(u,1.);},[&](double u){return P(u,-1.);},int(18+(hi-lo)/7.));
   };
   patch(blue,-1550,1630,0,1.2,.93);
   patch(cyan,-1570,1660,-.51,.77,.97);
   double dx=480*cos(.98*c);
   patch(ink,-761+dx,191+dx,-.41,.35,.73);
   patch(cyan,-1170-dx,126-dx,.77,.21,1.67);
   patch(bone,dx-821,dx+153,-.95,.159,1.31);
   patch(bone,419-dx,1173-dx,.53,.108,.86);
   if(hiss>.01){
    for(int i=0;i<97;++i){
     double x=(rnd(i+46)*2-1)*1120;
     double u=ff(.96*t+rnd(416+i));
     double side=i%2?1:-1;
     double v=side*(.47+u*(.4+3.7*rnd(i+146)));
     V q=F(x,v);
     V d=V{(i%3?-.6:.6),side}.rot(angle);
     pearl(q,d,taper(u,.47)*hiss*(1.1+10.4*sq(rnd(71+i)))*show,i%4==1?1.65:1.01,i%7==0?bone:i%3?cyan:blue);
    }
   }
   // shrinking sheet and thread overlap, without a freeze frame
  }
  if(t<56.29)return;
  double widen=S(56.29,56.403,t);
  double ap=1.-S(57.56,58.38,t);
  if(ap<=0)return;
  const double anchors[]={-1282,-651,-357,-136,123,382,613,1290};
  const double inst[]={56.92,snap[4],snap[2],snap[1],snap[0],snap[3],snap[5],57.03};
  for(int j=0;j<7;j++){
    double l=anchors[j],r=anchors[j+1];
    double a=t-inst[j], b=t-inst[j+1];
    double span=r-l;
    double closeLeft=S(0.,.359,a),closeRight=S(0.,.367,b);
    double v=min(closeLeft,closeRight);
    double k=max(0.,min(a,b));
    double part=(j%2?-1.:1.);
    auto shifted=[&](double u){
      double recoil=span*.32*(closeLeft*sq(1.-u)-closeRight*sq(u));
      double x=mix(l,r,u)+recoil;
      V p=tendon(x);
      double displacement=G(u,0.,.61)*closeLeft-G(u,1.,.61)*closeRight;
      V q=p+V{0,part*(displacement*147+66*v)};
      double head=(l+r)*.5;
      V target=V{head*(1.-.86*S(.08,.87,k)),part*(51.+181*sin(3.7*k)+37*j)*S(1.11,.09,k)};
      target=target.rot(k*1.76*part);
      return mix(q,core+target,v);
    };
    auto w=[&](double u){
     double b0=1.-G(u,0.,.24)*S(-.098,.001,a)-G(u,1.,.24)*S(-.09,.001,b);
     double w=(6.6+4.7*sq(sin((mix(l,r,u)+113)/81))+.86*cos(t*1.7))*max(0.,b0);
     w+=13.*(G(u,.11,.091)*closeLeft+G(u,.88,.1)*closeRight);
     return w*widen*ap*(1.-v);
    };
    stroke(blue,shifted,[&](double u){return w(u)*1.28;},81);
    stroke(cyan,[&](double u){return shifted(u)+V{0,-w(u)*.59};},[&](double u){return .69*w(u);},81);
    lens(bone,shifted,.24,.85,2.17*ap*(1.-v)*widen,1.4);
    pearl(shifted(.5),shifted(.5)-core,(15.+13*rnd(36+j))*v*ap,1.+k*1.24,j%2?blue:cyan);
    if(j!=0 && a>=0 && a<.83){
     V p=tendon(l);
     for(int n=0;n<15;n++){
       int h=j*74+n;
       double u=a/(.35+.46*rnd(h));if(u>1.)continue;
       V d=unit((n%2?pi:0)+1.84*(rnd(h+31)-.5));
       V q=p+d*((100+211*rnd(h+36))*u)+V{0,part*74*u*u};
       pearl(q,d,(3+10*sq(rnd(h+26)))*taper(u,.46)*ap,1.2+3.1*sq(1.-u),n%6==1?bone:n%2?cyan:blue);
     }
    }
  }
 }
