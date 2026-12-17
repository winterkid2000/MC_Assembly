#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include <inttypes.h>
#include <time.h>
#define PI 3.14159265358979323846
#define R 20.0
#define H 40.0
#define AREA (PI*R*R)
#define MASS (AREA*H)
extern void mc_run(uint64_t n);
extern double mc_uniform(uint64_t *state);
static uint64_t state=123456789, n, hits;
static double x,y,z,u,v,w,E,flight,dist,mu,muC,dep,score,escape;
static double hist_dep,hist_score,hist_escape,sum2_dep,sum2_score, bins[40];
static int bottom;
static double rnd(void){return mc_uniform(&state);}
/* NIST liquid-water total mass attenuation, cm2/g; density 1 g/cm3. */
static const double en[]={.001,.0015,.002,.003,.004,.005,.006,.008,.01,.015,.02,.03,.04,.05,.06,.08,.1,.15,.2,.3,.4,.5,.6,.8,1,1.25,1.5,2};
static const double att[]={4078,1376,617.3,192.9,82.78,42.58,24.64,10.37,5.329,1.673,.8096,.3756,.2683,.2269,.2059,.1837,.1707,.1505,.137,.1186,.1061,.09687,.08956,.07865,.07072,.06323,.05754,.04942};
static double total(double e){int i=1;while(i<27 && e>en[i])i++;return exp(log(att[i-1])+log(e/en[i-1])/log(en[i]/en[i-1])*log(att[i]/att[i-1]));}
/* Free-electron Klein-Nishina total per cm; H2O electron density. */
static double compton(double e){double a=e/.51099895, t=1+2*a; double f=(1+a)/(a*a)*(2*(1+a)/t-log(t)/a)+log(t)/(2*a)-(1+3*a)/(t*t);return 2*PI*2.8179403262e-13*2.8179403262e-13*(10*6.02214076e23/18.01528)*f;}
int source_start(void){hist_dep=hist_score=hist_escape=0;w=2*rnd()-1;double phi=2*PI*rnd(),s=sqrt(fmax(0,1-w*w));u=s*cos(phi);v=s*sin(phi);E=2; if(w<=0){hist_escape=E;return 0;} double t=10/w;x=t*u;y=t*v;z=0;if(x*x+y*y>=R*R){hist_escape=E;return 0;}return 1;}
int sample_distances(void){mu=total(E);muC=fmin(mu,compton(E));flight=-log(rnd())/mu;double a=u*u+v*v,b=x*u+y*v,c=x*x+y*y-R*R;double side=a>1e-20?(-b+sqrt(fmax(0,b*b-a*c)))/a:INFINITY;double plane=w>0?(H-z)/w:w<0?-z/w:INFINITY;bottom=w>0 && plane<=side;dist=fmin(side,plane);return flight>=dist;}
int collide(void){x+=flight*u;y+=flight*v;z+=flight*w;if(rnd()*mu>=muC){hist_dep+=E;return 0;}double q,k,st;do{q=2*rnd()-1;k=1/(1+E/.51099895*(1-q));st=1-q*q;}while(2*rnd()>k*k*(k+1/k-st));double old=E;E*=k;hist_dep+=old-E;if(E<.001){hist_dep+=E;return 0;}double p=2*PI*rnd(),s=sqrt(st);double ex,ey,ez,fx,fy,fz;double h=hypot(u,v);if(h>1e-12){ex=-v/h;ey=u/h;ez=0;fx=-w*u/h;fy=-w*v/h;fz=h;}else{ex=1;ey=0;ez=0;fx=0;fy=w>=0?1:-1;fz=0;}double un=q*u+s*(cos(p)*ex+sin(p)*fx),vn=q*v+s*(cos(p)*ey+sin(p)*fy),wn=q*w+s*(cos(p)*ez+sin(p)*fz);double norm=sqrt(un*un+vn*vn+wn*wn);u=un/norm;v=vn/norm;w=wn/norm;return 1;}
void score_exit(void){hist_escape=E;if(bottom){hits++;hist_score=1/w;int j=(int)(E/.05);if(j>39)j=39;bins[j]+=hist_score;}}
void finish_history(void){dep+=hist_dep;score+=hist_score;escape+=hist_escape;sum2_dep+=hist_dep*hist_dep;sum2_score+=hist_score*hist_score;}
static double rel(double sum,double sq){return sum>0&&n>1?sqrt(fmax(0,(n*sq-sum*sum)/(n-1)))/sum:0;}
int main(int argc,char**argv){n=argc>1?strtoull(argv[1],0,10):1000000;if(argc>2)state=strtoull(argv[2],0,10);if(!n||!state)return 1;clock_t t=clock();mc_run(n);printf("histories=%" PRIu64 "\nexit_crossings=%" PRIu64 "\nexit_fraction=%.9g\nfluence_cm-2_source-1=%.9g\nfluence_rel_se=%.6g\nlocal_dose_Gy_source-1=%.9g\ndose_rel_se=%.6g\nenergy_balance_MeV_source-1=%.12g\ncpu_seconds=%.6f\n",n,hits,(double)hits/n,score/n/AREA,rel(score,sum2_score),dep/n/MASS*1.602176634e-10,rel(dep,sum2_dep),(dep+escape)/n,(double)(clock()-t)/CLOCKS_PER_SEC);FILE*f=fopen("spectrum.csv","w");if(!f)return 2;fprintf(f,"energy_low_MeV,energy_high_MeV,fluence_per_source_cm2,normalized_fluence\n");for(int j=0;j<40;j++)fprintf(f,"%.2f,%.2f,%.12g,%.12g\n",j*.05,(j+1)*.05,bins[j]/n/AREA,score?bins[j]/score:0);fclose(f);return 0;}
