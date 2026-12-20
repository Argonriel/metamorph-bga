// Both halves sample the same simulation at the original song time.
void pairStudy(double t){
 clear(ink);foamStyle=0;
 Deep d(t);
 double x=335+92*S(21.74,23.29,t),mag=1.76,y=264;
 if(t>=24.32){x=235;mag=2.44;y=302;}
 if(t>=26.74){x=293;mag=2.17;y=317;}
 if(t>=28.54){x=948;mag=1.53;y=315;}
 if(t>=31.30){
   x=d.heroX();mag=1.47+.37*S(31.3,35.83,t);
   y=388-mag*(35.91-t)*93.*.86;
 }
 for(int j=0;j<2;j++){
  linked=j==1;save();tr({800.*j,0});
  M({2,0});L({798,0});L({798,900});L({2,900});clip();
  tr({400,y});sc(mag);tr({-x,-d.base(x)});d.paint();pop();
 }
 linked=true;
 // hairline divider
 M({799,0});L({801,0});L({801,900});L({799,900});fill(bone);
}
