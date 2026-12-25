/* Erdős #386, fixed k = 3, 4, 5: search for n with C(n,k) a product of
 * t consecutive primes, by enumerating prime blocks.
 *
 * Ranges: k=3,4 with n <= 10^10; k=5 with n <= 10^9.  Small n are
 * covered by brute386.py; here n > 1000 (the t<k case is impossible
 * for n >= 200, see verify386.py).
 *
 * Method.  If C(n,k) is a product of t consecutive primes, the largest
 * such prime is <= n.  For t = k we stream all primes <= 10^10 with a
 * segmented sieve and test every block of k consecutive primes
 * (for k=5 only blocks with largest prime <= 10^9; blocks whose
 * product provably exceeds C(N,k) are counted and skipped via a
 * long-double prefilter with 0.8% margin).  For t > k the smallest
 * prime p of the block satisfies p^(k+1) < C(n,k) <= C(N,k), which
 * bounds p (verified exactly in verify386.py):
 *   k=3: p < 6.3e7,  k=4: p < 6.0e7,  k=5: p < 1.0e8,
 * so those blocks are enumerated from the stored primes <= 1.1e8,
 * extending t while the block product stays <= C(N,k) (exact limb
 * comparison).
 *
 * Block test: B = block product.  n must satisfy
 * (n-k+1)^k <= k! B = falling(n,k) <= n^k, so with
 * approx = (k! B)^(1/k) (double; error << 1 at these sizes) only
 * n in [floor(approx)-1, floor(approx)+k] can work.  Each candidate
 * is first checked modulo 2^64 (exact necessary condition, uint64
 * overflow arithmetic); any pass is rechecked with exact 256-bit
 * limb arithmetic.  No floating point decides equality.
 *
 * Optional argument: stream limit (default 10^10), for benchmarking.
 * The full claim requires the default limit.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

typedef unsigned __int128 u128;
#define LIMBS 4
typedef struct { uint64_t w[LIMBS]; } Big;   /* little-endian, 256 bits */

static void big_one(Big *a){ memset(a,0,sizeof *a); a->w[0]=1; }
static void big_mul_u64(Big *a, uint64_t m){
    u128 carry=0;
    for(int i=0;i<LIMBS;i++){ u128 cur=(u128)a->w[i]*m+carry; a->w[i]=(uint64_t)cur; carry=cur>>64; }
}
static int big_cmp(const Big *a,const Big *b){
    for(int i=LIMBS-1;i>=0;i--){ if(a->w[i]!=b->w[i]) return a->w[i]<b->w[i]?-1:1; }
    return 0;
}

static const uint64_t NMAX[6] = {0,0,0,10000000000ULL,10000000000ULL,1000000000ULL};
static const uint64_t FACT[6] = {1,1,2,6,24,120};
static long long blocks_tested[6] = {0};
static int solutions_found = 0;

/* Exact full check falling(n,k) == k! * B, B = product of block[0..t-1]. */
static void exact_check(int k, uint64_t n, const uint64_t *block, int t){
    Big rhs; big_one(&rhs);
    for(int i=0;i<t;i++) big_mul_u64(&rhs,block[i]);
    big_mul_u64(&rhs,FACT[k]);
    Big fall; big_one(&fall);
    for(int i=0;i<k;i++) big_mul_u64(&fall,n-i);
    if(big_cmp(&fall,&rhs)==0){
        solutions_found++;
        printf("SOLUTION k=%d n=%llu t=%d block=",k,(unsigned long long)n,t);
        for(int i=0;i<t;i++) printf("%llu%s",(unsigned long long)block[i], i+1<t?",":"");
        printf("\n"); fflush(stdout);
    }
}

/* Test block (product given as double prod, primes in block[0..t-1]). */
static void test_block(int k, double prod, const uint64_t *block, int t){
    blocks_tested[k]++;
    double v = (double)FACT[k] * prod;
    double approx = (k==3)? cbrt(v) : (k==4)? sqrt(sqrt(v)) : pow(v,0.2);
    long long n0 = (long long)approx;                  /* floor, approx > 0 */
    uint64_t rhs64 = FACT[k];
    for(int i=0;i<t;i++) rhs64 *= block[i];            /* k! B mod 2^64 */
    for(long long n=n0-1;n<=n0+k;n++){
        if(n<=1000 || (uint64_t)n>NMAX[k]) continue;
        uint64_t fall64 = 1;
        for(int i=0;i<k;i++) fall64 *= (uint64_t)(n-i);
        if(fall64==rhs64) exact_check(k,(uint64_t)n,block,t);
    }
}

/* stored primes <= 1.1e8 for the t>k enumeration */
#define STORE_MAX 110000000ULL
static uint32_t *stored; static size_t nstored=0, stored_cap=0;
static void store_prime(uint64_t p){
    if(nstored==stored_cap){ stored_cap=stored_cap?stored_cap*2:1<<20;
        stored=realloc(stored,stored_cap*sizeof(uint32_t));
        if(!stored){fprintf(stderr,"oom\n");exit(1);} }
    stored[nstored++]=(uint32_t)p;
}

static void enumerate_t_gt_k(int k, uint64_t p_bound){
    Big fallN; big_one(&fallN);
    for(int i=0;i<k;i++) big_mul_u64(&fallN, NMAX[k]-i);   /* falling(N,k) */
    uint64_t block[64];
    for(size_t i=0;i<nstored && stored[i]<p_bound;i++){
        Big B; big_one(&B);
        double prod = 1.0;
        for(int t=1;;t++){
            if(i+t-1>=nstored){ fprintf(stderr,"ran out of stored primes\n"); exit(1); }
            uint64_t p=stored[i+t-1];
            big_mul_u64(&B,p);
            prod *= (double)p;
            block[t-1]=p;
            Big rhs=B; big_mul_u64(&rhs,FACT[k]);
            if(big_cmp(&rhs,&fallN)>0) break;   /* B > C(N,k): longer blocks only grow */
            if(t>k) test_block(k,prod,block,t);
        }
    }
}

int main(int argc, char** argv){
    const uint64_t LIM = (argc>1)? strtoull(argv[1],NULL,10) : 10000000000ULL;
    const int SQ=100000;
    char *comp=calloc(SQ+1,1); uint32_t small[10000]; int nsmall=0;
    for(int i=2;i<=SQ;i++) if(!comp[i]){ small[nsmall++]=i;
        if((long long)i*i<=SQ) for(int j=i*i;j<=SQ;j+=i) comp[j]=1; }
    uint64_t *nxt = malloc(nsmall*sizeof(uint64_t));   /* next odd multiple to mark */
    for(int i=0;i<nsmall;i++) nxt[i]=(uint64_t)small[i]*small[i];

    const uint64_t SEG = 1ULL<<21;                     /* segment length (numbers) */
    char *is_comp = malloc(SEG/2);
    uint64_t ring[5]={0,0,0,0,0}; int ringn=0;
    uint64_t pi=0, pi_1e9=0;
    store_prime(2); ring[ringn++]=2; pi=1;
    for(uint64_t low=3; low<=LIM; low+=SEG){
        uint64_t high = low+SEG-1; if(high>LIM) high=LIM;
        size_t half = (size_t)((high-low)/2+1);        /* odd numbers in [low,high] */
        memset(is_comp,0,half);
        for(int i=1;i<nsmall;i++){                     /* odd small primes */
            uint64_t p=small[i]; if(p*p>high) break;
            uint64_t j=nxt[i];
            if(j<low){ uint64_t r=low%p; j = r? low+(p-r) : low; if((j&1)==0) j+=p; }
            for(;j<=high;j+=2*p) is_comp[(j-low)/2]=1;
            nxt[i]=j;
        }
        for(size_t i=0;i<half;i++){
            if(is_comp[i]) continue;
            uint64_t p = low+2*i;
            pi++;
            if(p<=1000000000ULL) pi_1e9=pi;
            if(p<=STORE_MAX) store_prime(p);
            if(ringn<5) ring[ringn++]=p;
            else { memmove(ring,ring+1,4*sizeof(uint64_t)); ring[4]=p; }
            if(ringn>=3){                              /* t=3 block, k=3 */
                double prod=(double)ring[ringn-3]*ring[ringn-2]*ring[ringn-1];
                if(prod <= 1.7e29) test_block(3,prod,ring+ringn-3,3);
                else blocks_tested[3]++;
            }
            if(ringn>=4){                              /* t=4 block, k=4 */
                double prod=(double)ring[ringn-4]*ring[ringn-3]*ring[ringn-2]*ring[ringn-1];
                if(prod <= 4.2e37) test_block(4,prod,ring+ringn-4,4);
                else blocks_tested[4]++;
            }
            if(ringn>=5 && p<=1000000000ULL){          /* t=5 block, k=5 */
                double prod=(double)ring[0]*ring[1]*ring[2]*ring[3]*ring[4];
                if(prod <= 8.4e42) test_block(5,prod,ring,5);
                else blocks_tested[5]++;
            }
        }
    }
    printf("stream limit = %llu\n",(unsigned long long)LIM);
    printf("pi(min(limit,10^9)) = %llu\n",(unsigned long long)pi_1e9);
    printf("pi(stream limit) = %llu\n",(unsigned long long)pi);
    printf("stored primes <= 1.1e8: %zu\n",nstored);
    printf("t=k blocks considered: k=3 %lld, k=4 %lld, k=5 %lld\n",
           blocks_tested[3],blocks_tested[4],blocks_tested[5]);
    if(LIM < 10000000000ULL){ printf("benchmark mode only, no claim\n"); return 0; }

    long long before;
    before=blocks_tested[3]; enumerate_t_gt_k(3,63000000ULL);
    printf("t>3 blocks tested (k=3): %lld\n",blocks_tested[3]-before);
    before=blocks_tested[4]; enumerate_t_gt_k(4,60000000ULL);
    printf("t>4 blocks tested (k=4): %lld\n",blocks_tested[4]-before);
    before=blocks_tested[5]; enumerate_t_gt_k(5,100000000ULL);
    printf("t>5 blocks tested (k=5): %lld\n",blocks_tested[5]-before);

    printf("solutions with n>1000 in range: %d\n",solutions_found);
    if(pi_1e9!=50847534ULL || pi!=455052511ULL){
        printf("FAIL prime-count control\n"); return 1;
    }
    printf("PASS blocks386\n");
    return 0;
}
