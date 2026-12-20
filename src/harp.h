 // Pull the horizontal crest into a harp. Each key excites one ribbon; a
 // displacement and pearl of light propagate away from that contact.
 double openHarp()const{
    return S(39.97,41.78,t)*S(46.72,45.12,t);
 }
 void harp(){
   double o=openHarp();
   if(o<.0001)return;
   double dt=t-42.59;
   double load=.79+.12*G(dt,.42,1.26)+.115*sin(2.1*dt+.3)+.066*pluck;
   double mid=71.*sin(2.1*dt-.5)+36*cos(1.41*dt);
   double take=S(40.27,42.72,t)*S(46.26,44.16,t);
   for(int j=0;j<9;j++){
     double v=(j-4.)/4.;
     int k=61*j-23;
     double orb=.76+.71*rnd(k+3);
     double bulge=0.;
     struct Wave{double x,age,lift,pin;};
     vector<Wave> waves;
     for(auto b:beat){
       if(b.a>1.73)continue;
       int key=(b.i*7+3)%9;
       bulge+=G(double(j),key,1.1)*b.amp*S(-.08,.04,b.a)*S(.81,.1,b.a);
       // Pull the string down to the striking point before releasing it.
       double pin=G(double(j),key,1.17)*S(-.228,-.007,b.a)*S(.20,.0,b.a);
       double age=b.a-.022*abs(j-key);
       double target=G(double(j),key,.96)+.19*G(double(j),key,2.9);
       double lift=target*(j<5?-1.:1.)*b.amp*S(-.017,.052,age)*S(1.71,.13,age);
       if(abs(lift)>.0001||pin>.0001)waves.push_back({b.X,age,lift,pin});
     }
     auto line=[&](double x){
       double p=(x-mid)*.0044*(1.+.083*v*sin(1.2*dt)+.067*cos(1.8*dt));
       double phase=.89*dt-1.08*v;
       double a=sin(p*(.89+.24*v)+phase);
       double opening=sin(1.05*dt-1.);
       double b=sin(p*.95-.64*dt+1.47*opening);
       double f=1.-G(p,.0,.54);
       double tension=G(p,0.,2.37);
       double fan=.65*v*cos(phase*.3+p+.63)+.33*sin(p+.88*dt-1.21*v);
       double bow=191.*v*a+53*sin(2.18*p+1.68*dt+v*2.16)+105.*b;
       double h=fan*251*f+bow*.37;
       h=mix(h,226.*(sin(1.66*v+.89*dt)*sin(p+.13*v)+.173*sin(2.33*p+1.23*dt-.64*v)+.116*cos(.64*p+2.4*dt+.18*v))*(.69+.31*tension),take);
       double lift=0.,hold=1.;
       for(auto &q:waves){
         double dx=x-q.x;
         double s=q.age-(sqrt(dx*dx+2500.)-50.)*.00107;
         double impulse=G(s,.035,.141)-.43*G(s,.317,.218)+.23*G(s,.67,.159);
         lift+=q.lift*impulse;
         if(q.pin>.0)hold*=1.-q.pin*G(dx,0.,185.);
       }
       h*=1.-.77*G(p,.0,.83);
       return at(x,o*(h*hold*load+93.*lift));
     };
     C pigment=j==1||j==4||j==8?cyan:j==6?bone:blue;
     double size=(j==6?4.2:j==0||j==7?2.1:j==4||j==2?16.:7.8)*(.85+.26*sin(1.83*dt+.74*j))+7.1*bulge;
     double width=o*size;
     double off=181.*sin(dt+j*1.41);
     auto weight=[&](double x){
       double w=.106+.831*sq(sin(.0041*x+.79*v+.58*dt));
       return (.13+w)*(.27+.88*S(.0,227.,abs(x-mid)));
     };
     auto strokeRibbon=[&](C col,double pivot,double rad,double iso,double maxw){
       if(width*maxw<.15)return;
       auto pos=[&](double u){
         double x=pivot+rad*(2.*u-1.);
         return line(x)+V{0,width*iso*weight(x)}.rot(angle);
       };
       auto w=[&](double u){
         double x=pivot+rad*(2.*u-1.);
         return width*maxw*weight(x)*taper(pow(u,orb),.81);
       };
       stroke(col,pos,w,int(rad/4.1)+13);
     };
     double roll=-109.+447.*cos(dt*1.1+j*.67);
     strokeRibbon(pigment,off,1073.,.0,1.29);
     if(j==4||j==2){
       strokeRibbon(ink,-off,702.,.63,.18);
       strokeRibbon(j==4?bone:cyan,off,565.,-1.63,.109);
       for(int s:{-1,1}){
         double z=ff(.53*dt+j*.41+.37*s);
         double x=mid+s*(101+574.*z);
         for(int i=0;i<3;i++){
             double xx=x-i*s*29.;
             double r=o*taper(z)*(4.7-1.39*i);
             V p=line(xx)+V{0,-2.29*width*weight(xx)-14.}.rot(angle);
             pearl(p,(line(xx+4.)-line(xx))*s,r,2.5,j==4?bone:cyan);
         }
       }
     }
     if(j%3==1)strokeRibbon(bone,roll,473.,.91,.219);
     if(j==6)strokeRibbon(cyan,-roll,683.,2.1,.17);
     for(auto b:beat){
       if((b.i*7+3)%9!=j||b.a<=0||b.a>=1.29)continue;
       for(int s:{-1,1}){
         double x=b.X+s*b.a*954.;
         auto fn=[&](double u){return line(x+s*u);};
         double r=o*8.*b.amp*S(0.,.061,b.a)*S(1.29,.12,b.a);
         lens(bone,fn,-213,61.,r*.81,1.67,34);
         pearl(fn(61),fn(61)-fn(58),r*.91,1.56,bone);
         C cue=b.i%2?cyan:bone;
         for(int q=0;q<3;q++){
            double u=81.+q*(17.+1.1*r);
            pearl(fn(u),fn(u)-fn(u-5.),r*(.51-.15*q),1.8+.73*q,cue);
         }
       }
     }
   }
 }
