/* Independent replay: exact carry-free GMP convolution, no floating point. */
#include <gmp.h>
#include <zlib.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define N 2408448
#define D UINT64_C(1000000000000000000)
#define DONOR 1571695
#define RECEIVER 1975264
#define MOVE UINT64_C(1896385)
typedef struct { uint64_t w[3]; } U192;
static void fail(const char *s){fprintf(stderr,"FAIL: %s\n",s);exit(1);}
static int cmp(U192 a,U192 b){for(int j=2;j>=0;--j)if(a.w[j]!=b.w[j])return a.w[j]>b.w[j]?1:-1;return 0;}
static void print192(U192 a){mpz_t z;mpz_init(z);mpz_import(z,3,-1,8,0,0,a.w);gmp_printf("%Zd",z);mpz_clear(z);}
static U192 direct(const uint64_t *a,size_t n,uint64_t d,long k){U192 t={{0,0,0}};for(size_t i=0;i<n;++i){long j=(long)i+k;if(j<0||j>=(long)n)continue;unsigned __int128 x=(unsigned __int128)a[i]*(d-a[j]);unsigned __int128 y=(unsigned __int128)t.w[0]+(uint64_t)x;t.w[0]=(uint64_t)y;unsigned __int128 z=(unsigned __int128)t.w[1]+(uint64_t)(x>>64)+(y>>64);t.w[1]=(uint64_t)z;t.w[2]+=(uint64_t)(z>>64);}return t;}
static U192 *conv(const uint64_t *a,size_t n,uint64_t d){size_t m=2*n-1;U192 *p=calloc(n,sizeof(U192)),*q=calloc(n,sizeof(U192)),*c=calloc(m,sizeof(U192));if(!p||!q||!c)fail("allocation");for(size_t i=0;i<n;++i){p[i].w[0]=a[n-1-i];q[i].w[0]=d-a[i];}mpz_t x,y,z;mpz_inits(x,y,z,NULL);mpz_import(x,n*3,-1,8,0,0,p);mpz_import(y,n*3,-1,8,0,0,q);free(p);free(q);mpz_mul(z,x,y);size_t words=0;if(mpz_sizeinbase(z,2)>m*192)fail("overflow");mpz_export(c,&words,-1,8,0,0,z);mpz_clears(x,y,z,NULL);return c;}
static void mass(const uint64_t *a){unsigned __int128 sum=0;for(size_t i=0;i<N;++i){if(a[i]>D)fail("height");sum+=a[i];}if(sum!=(unsigned __int128)(N/2)*D)fail("mass");}
static void scan(const uint64_t *a,const char *label,const char *expect,long expected_lag,const char *second_expect){U192 *c=conv(a,N,D),hi={{0}},second={{0}};long lag=0,secondlag=0;size_t ties=0;for(size_t j=0;j<2*N-1;++j){long k=(long)j-(N-1);int r=cmp(c[j],hi);if(r>0){second=hi;secondlag=lag;hi=c[j];lag=k;ties=1;}else if(r==0){++ties;}else if(cmp(c[j],second)>0){second=c[j];secondlag=k;}}mpz_t z,v;mpz_inits(z,v,NULL);mpz_import(z,3,-1,8,0,0,hi.w);if(mpz_set_str(v,expect,10)||mpz_cmp(z,v)||lag!=expected_lag||ties!=1)fail("maximum or uniqueness mismatch");if(second_expect){mpz_import(z,3,-1,8,0,0,second.w);if(mpz_set_str(v,second_expect,10)||mpz_cmp(z,v))fail("second maximum mismatch");}mpz_clears(z,v,NULL);if(cmp(direct(a,N,D,lag),hi))fail("direct resummation mismatch");printf("%s: shifts=%d max=",label,2*N-1);print192(hi);printf(" lag=%ld ties=%zu second=",lag,ties);print192(second);printf(" second_lag=%ld PASS\n",secondlag);free(c);}
int main(int argc,char **argv){if(argc==2&&!strcmp(argv[1],"--selftest")){uint64_t a[]={1,8,0,9,5,7};size_t n=6;U192 *c=conv(a,n,10);for(size_t i=0;i<2*n-1;++i)if(cmp(c[i],direct(a,n,10,(long)i-(n-1))))fail("selftest");free(c);puts("selftest PASS");return 0;}if(argc!=2)fail("usage: verify input.gz");uint64_t *a=malloc((size_t)N*8);if(!a)fail("allocation");gzFile f=gzopen(argv[1],"rb");if(!f)fail("open gzip");unsigned char raw[8];for(size_t i=0;i<N;++i){if(gzread(f,raw,8)!=8)fail("short gzip");uint64_t v=0;for(int j=7;j>=0;--j)v=(v<<8)|raw[j];a[i]=v;}if(gzread(f,raw,1)!=0||gzclose(f)!=Z_OK)fail("trailing bytes or gzip error");mass(a);if(a[DONOR]!=UINT64_C(987142636220737888)||a[RECEIVER]!=UINT64_C(3017515718419046))fail("source cells");scan(a,"Feng source","458635489014832052367632962861160533638032",780144,"458635489014832044782089599503721612600912");a[DONOR]-=MOVE;a[RECEIVER]+=MOVE;mass(a);scan(a,"M320 refinement","458635489014832048682162013820514266447872",780144,NULL);free(a);return 0;}
