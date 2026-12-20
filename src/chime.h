 // Two droplets from the lower lip of the last bubble. They turn back
 // toward the foreground thread of the first piano ripple.
 void chime()const{
   constexpr double pulseAt=35.91;
   if(t<pulseAt||t>36.82||beat.empty())return;
   Beat b=beat.front();
   if(b.i!=1||b.a<=0)return;
   double u=b.a/b.life;
   double R=(17+(72*(1-exp(-17*b.a))+408*(1-pow(1-u,1.61)))*b.amp)*(.94+.09*cos(.53*c+b.i));
   double w=23.3*b.amp*S(-.021,.047,b.a)*pow(1.-u,.81)*(.91+.09*cos(7*u))*show;
   w*=.8+.2*S(0.,.071,b.a);
   for(int j=0;j<2;++j){
      const double note=(j?2188.:2179.)/60.;
      double a=t-note,release=pulseAt;
      if(a>.34)continue;
      double v=sat((t-release)/(note-release)),dir=j?-1.:1.;
      double q=pi*.5-dir*(.176+(.464+.017*j)*v);
      auto atRim=[&](double k){return pool(b,R,k);};
      auto normal=[&](double k){return (atRim(k-.014)-atRim(k+.014)).unit().perp();};
      auto thread=[&](double k){return atRim(k)+normal(k)*(.83*w*taper(pow((k-.08)/3.,.71),.78));};
      V N=normal(q),D={N.y,-N.x},p=thread(q);
      double r=(j?30.:19.5)*S(.0,.19,v);
      double press=S(-.085,-.031,a),merge=S(-2./60.,0.,a);
      double width=r*(1.+.23*press+.28*merge),height=r*(.94-.19*press-.22*merge);
      double flight=sat((t-release)/(note-release-2./60.));
      V track=N*(4*flight*(1.-flight)*(j?104.:74.));
      V ctr=p+track+N*(height*(1.-.31*merge)-1.7*press);
      if(a<0.){
        double lean=atan2(D.y,D.x),phase=-1.6+dir*(1-v)*.87;
        double g=r*(1.-.15*merge);
        if(v>.01&&a<-.012)ellipse(ctr,width*.94,height*.91,lean,ink);
        arclet(ctr,width,height,lean,phase+1.6,3.63,g*.149,blue,1.27);
        arclet(ctr,width,height,lean,phase-1.12,2.58,g*.129,cyan,.62);
        arclet(ctr,.85*width,.80*height,lean,3.34,.99,g*.06,bone,.73);
      }
      if(a<0.)continue;
      double f=a/.34;
      double gain=1.-f,range=r/R*(.91+4.1*f);
      lens(cyan,thread,q-range,q+range,.245*r*gain*gain,.77,32);
      lens(bone,thread,q-.68*range,q+.63*range,.109*r*sq(gain),1.1,32);
      for(int i=0;i<5;i++){
        double z=sat(a/(.19+.14*rnd(i+90*j)));
        double dx=(i-2)*.83,h=.49+1.02*rnd(i*73+917*j);
        pearl(p+D*(dx*z*r)+N*(4*z*(1-z)*r*h),D*dx+N*(4-8*z),.105*r*taper(z),1.58,i==2?bone:i%2?cyan:blue);
      }
   }
 }
