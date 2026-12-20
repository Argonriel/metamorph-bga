 // Read the lower edge of the actual painted wave, including all the ribbons
 // painted beyond the geometrical interface. This is a small offscreen pass,
 // independent of the camera and output resolution.
 struct Edge {
   enum {W=496,H=W*9/16};
   double x0,y0,scale;
   C inkAt[W];
   double edgeY[W];
   Edge(const Deep& d,double x,double r){
    Context *dest=g;
    scale=min(3.25, W/(max(7.,r)*3.42));
    x0=x-W*.5/scale; y0=d.base(x)-H*.48/scale;
    {
      Frame frame(W);clear(ink);sc(scale*1600./W);tr({-x0,-y0});
      d.paintSurface();
      cairo_surface_flush(frame.surf);
      for(int i=0;i<W;i++){
       int j=H-1;
       for(;j>0;j--)if((frame.a[j*W+i]&255)>109)break;
       edgeY[i]=y0+(j+1.)/scale;
       double turb=0,milk=0;
       for(int k=0;k<4;k++){
         C a=frame.a[max(0,j-k)*W+i]&0xffffff;
         double b=(a&255)-30.,g1=((a>>8)&255)-14.;
         double weight=(k==0?1.:k==1?.74:.34);
         if(b>18)turb+=weight*(g1-.70*b);
         if((a>>16)>157)milk+=weight;
       }
       inkAt[i]=milk>1.17?bone:turb>0.?cyan:blue;
      }
    }
    g=dest;
    for(int i=2;i<W-2;i++)if(inkAt[i-1]==inkAt[i+1]&&inkAt[i]!=inkAt[i-1])inkAt[i]=inkAt[i-1];
   }
   int index(double x)const{return clamp(int((x-x0)*scale),0,W-1);}
   double y(double x)const{return edgeY[index(x)];}
   C tone(double x)const{return inkAt[index(x)];}
 };
 struct Orientation {bool ready;C hue;double offset;};
 static double principal(double a){return atan2(sin(a),cos(a));}
 Orientation contactPhase(Air b)const{
    static thread_local Orientation plans[5][101]{};
    auto &out=plans[foamStyle][b.id];
    if(out.ready)return out;
    const bool hero=b.id==100;
    const double at=hero?(tapped()?35.8166666667:accented(38)):b.hit-(tapped()?2./60.:0.);
    double sea=0,sky=0;
    // At contact the ellipse has rotated onto the local tangent. Sample a
    // small arc about its top, across several frames, not just one pixel.
    for(int j=-1;j<=1;j++){
      Deep future(at+j*(hero?.116:.039));
      double x=future.axis(b);
      Edge edge(future,x,b.r);
      double ang=atan((future.base(x+1)-future.base(x-1))*.5);
      for(int i=-13;i<=13;i++){
       double u=i/13.;
       double X=x+b.r*(.88*sin(ang)+.53*u);
       double w=(j==0?1.33:1.)*exp(-2.18*u*u);
       if(edge.tone(X)==blue)sea+=w;else sky+=w;
      }
    }
    // The two arc lengths and the phase velocity stay fixed. Solve for the
    // nearest initial angle that brings a wide part of the right arc on top.
    C hue=sky>sea?cyan:blue;
    double phase=b.id*.98+at*.96;
    double mid=hue==cyan?.015:3.554;
    double error=principal(-pi*.5-phase-mid);
    double span=hero?.077:(hue==cyan?.30:.49);
    double bias=.38*span*(rnd(1743+b.id)*2-1);
    double angle=error-clamp(error*.72+bias,-span,span);
    out={true,hue,angle};
    return out;
 }
 // Edge correction is confined to the paint on the bubble. An ATOP mask
 // prevents the colour from entering the sky, the sea, or the hollow centre.
 void touchBand(V ctr,double r,const Edge& edge)const{
    int lo=edge.index(ctr.x-r*1.46),hi=edge.index(ctr.x+r*1.46);
    double drop=.114*r+1.1;
    cairo_set_operator(g,5);
    for(int i=lo;i<=hi;){
      int j=i+1;
      while(j<=hi&&edge.inkAt[j]==edge.inkAt[i])++j;
      auto point=[&](int k,double h){
        double x=edge.x0+k/edge.scale,y=edge.edgeY[min(k,int(Edge::W)-1)];
        if(h>0.) {
          double into=min(k-i,j-k)/edge.scale;
          h*=.075+.925*S(0.,1.44*drop,into);
        }
        return V{x,y+h};
      };
      M(point(i,-drop));
      for(int k=i;k<=j;k+=2)L(point(k,-drop));
      L(point(j,-drop));L(point(j,drop));
      for(int k=j;k>=i;k-=2)L(point(k,drop));
      L(point(i,drop));fill(edge.inkAt[i]);
      i=j;
    }
    cairo_set_operator(g,2);
 }
