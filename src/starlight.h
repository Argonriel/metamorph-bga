#pragma once
// Each point in the opening sky has a unique mate in Coda::keys.
// A fixed design with several pairs of very small neighbours gives the stars
// a spatial signature independent of the travelling camera.
namespace Lights {
struct Star {V p;double r,turn; C color;};
constexpr Star atlas[]={
 {{392,118},9.,-.13,bone},{{641,202},7.,.21,cyan},{{151,241},9.4,-.21,bone},
 {{317,354},5.2,.32,cyan},{{1178,331},6.4,-.09,cyan},{{942,115},8.2,.11,bone},
 {{1428,212},11.8,.22,bone},{{1314,103},6.,-.11,cyan},{{1044,306},8.,.16,bone},
 {{610,78},6.3,-.34,cyan},{{505,254},10.8,.21,bone},{{343,151},5.5,.17,cyan},
 {{1189,164},7.6,-.03,bone},{{1283,272},7.2,.08,cyan},{{1508,356},6.6,-.16,cyan},
 {{1357,70},5.5,-.27,bone},{{734,64},9.8,.19,bone},{{489,347},7.8,-.13,bone},
 {{100,93},6.,.32,cyan},{{239,197},7.7,-.23,bone},{{978,350},5.8,.03,cyan},
 {{1079,83},12.8,-.18,bone}};
double dotSize(const Star& star){return .57+.184*star.r;}
C dye(const Star& star){return star.color==cyan?blue:tint(blue,cyan,.87);}
void opening(double t){
 if(t<=0||t>=16.42)return;
 for(int j=0;j<int(size(atlas));++j){
   const auto& star=atlas[j];
   double born=.023+2.36*rnd(j+340);
   double light=S(born,born+.61,t)*S(16.42,14.88,t);
   double phase=t*(2.09+1.97*rnd(j+81))+tau*rnd(j+194);
   double pulse=.5+.5*sin(phase+.69*sin(.91*t+j));
   V p=star.p+V{4.6*sin(t*.31+j),5.31*cos(t*.44+j*.51)};
   C c=tint(ink,dye(star),.36+.64*pulse);
   ball(p,dotSize(star)*light*(.66+.37*pulse+.17*pow(pulse,7)),c);
 }
}
}
