// The contact point moves off-centre. Two rounded lobes have one common
// contour until the cross-section at their waist shrinks to zero.
// split = 0, 1, 2 correspond to one cell, pinch-off and two separated cells.
template<class Map> void divideCell(Map surface,double split,double bias,double rim=0.,int samples=86,C col=ink){
 double f=clamp(split,0.,2.);
 if(f<1.)f=1.-pow(1.-f,1.69);else f=1.+pow(f-1.,1.27);
 double blur=.055*sq(1.-f*.49)+.0004;
 double z0=sqrt(blur),z1=sqrt(1.+blur);
 double center=.5*(z1+z0)*min(f,1.)+.078*max(0.,f-1.);
 double edge=max(0.,sqrt(max(0.,sq(max(0.,2*center-z1))-blur)));
 for(int j=0;j<(edge>.000001?2:1);j++){
  double a=j?edge:-1.,b=j?1.:(edge>.000001?-edge:1.);
  auto side=[&](double u,double face,double offset=0.){
    double x=mix(a,b,.5-.5*cos(pi*u));
    double y=sqrt(max(0.,1.-sq((sqrt(x*x+blur)-center)/(z1-center))));
    double s=x+bias*(1.-x*x);
    return surface(s,(face+offset)*y*(1.-bias*.94*x));
  };
  // Each daughter takes a separate highlight when the new wall thickens.
  if(rim>.0001&&edge>.0001){
    carve(false);
    double face=j?1.:-1.;
    auto lip=[&](double u,double s){
       double v=(j?.018:.119)+.824*u;
       return side(v,face,face*rim*s*taper(pow(u,j?.76:1.38),.97));
    };
    band(blue,[&](double u){return lip(u,-.07);},[&](double u){return lip(u,1.);},79);
    if(samples>120)band(bone,[&](double u){return lip(.207+.641*u,.63+.204*taper(u));},[&](double u){return lip(.207+.641*u,.63-.204*taper(u));},57);
    carve(true);
  }
  band(col,[&](double u){return side(u,-1);},[&](double u){return side(u,1);},samples);
 }
}
