// Relaxed Michelson minima at orders four through six. Standard C++17.
#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <unordered_map>
#include <vector>

using I = std::int64_t;
using Vec = std::array<I,6>;
using Digits = std::array<int,14>;
using Code = std::array<Digits,3>;
static_assert(std::numeric_limits<int>::digits >= 31);

void require(bool ok) {
    if (!ok) throw std::runtime_error("verification failure");
}
struct Hash {
    std::size_t operator()(const Vec& v) const {
        std::uint64_t h = 1;
        for (I a : v) h = h * 1000000007u + static_cast<std::uint64_t>(a);
        return static_cast<std::size_t>(h);
    }
};
Vec operator+(Vec a, const Vec& b) {
    for (int j=0; j<6; ++j) a[j] += b[j];
    return a;
}
Vec operator-(Vec a, const Vec& b) {
    for (int j=0; j<6; ++j) a[j] -= b[j];
    return a;
}
I binom(int n, int k) {
    I v=1;
    for (int i=1; i<=k; ++i) v=v*(n-i+1)/i;
    return v;
}

// All vectors are Taylor coefficients at y=1, truncated modulo (y-1)^r.
// side 0 multiplies by 256/sqrt(y), side 1 by 256*sqrt(y).
Vec twist(int r, int side, const Vec& a) {
    const int c[2][6]={{256,-128,96,-80,70,-63},{256,128,-32,16,-10,7}};
    Vec b{};
    for (int j=0; j<r; ++j)
        for (int k=0; k<=j; ++k) b[j] += c[side][k]*a[j-k];
    return b;
}
Vec divide(Vec a) {
    for (I& v : a) {
        require(v%256==0);
        v/=256;
    }
    return a;
}
std::uint64_t signature(const Vec& a) {
    std::uint64_t v=0;
    for (I x : a) v=256*v+(static_cast<std::uint64_t>(x)&255u);
    return v;
}

// Group by actual position modulo 3 within one parity.
struct Row {
    Vec cost;
    Digits d;
};
struct Group {
    std::vector<int> position;
    std::vector<Vec> column;
    std::vector<Row> rows;

    void generate(int left, int first, Row cur) {
        if (left==0) {
            rows.push_back(cur);
            return;
        }
        int size=static_cast<int>(position.size());
        for (int i=first; i<size; ++i) {
            if (cur.d[i]==2) continue;
            Row next=cur;
            ++next.d[i];
            next.cost=next.cost+column[i];
            generate(left-1,i,next);
        }
    }
};

struct Side {
    int r, parity;
    Vec full{};
    Group group[3];

    Side(int n, int order, int p) : r(order), parity(p) {
        for (int j=p; j<n; j+=2) {
            Vec a{};
            for (int k=0; k<r; ++k) a[k]=binom(j/2,k);
            Vec cost=twist(r,p,a);
            Group& g=group[j%3];
            g.position.push_back(j);
            require(g.position.size()<=14);
            g.column.push_back(cost);
            full=full+cost;
        }
    }

    template<class Accept>
    void enumerate(const std::array<int,3>& losses, Accept accept) {
        for (int i=0; i<3; ++i) {
            group[i].rows.clear();
            group[i].generate(losses[i],0,Row{});
        }
        std::array<int,3> s{0,1,2};
        std::sort(s.begin(),s.end(),[&](int a,int b){
            return group[a].rows.size()<group[b].rows.size();
        });
        std::unordered_multimap<std::uint64_t,const Row*> by_signature;
        for (const Row& z : group[s[2]].rows)
            by_signature.emplace(signature(z.cost),&z);
        for (const Row& x : group[s[0]].rows) {
            for (const Row& y : group[s[1]].rows) {
                Vec rem=full-x.cost-y.cost;
                auto range=by_signature.equal_range(signature(rem));
                for (auto it=range.first; it!=range.second; ++it) {
                    const Row& z=*it->second;
                    Vec key=divide(rem-z.cost); // E/sqrt(y) or sqrt(y)*O
                    if (parity==1) key=divide(twist(r,0,key)); // recover O
                    Code code{};
                    code[s[0]]=x.d;
                    code[s[1]]=y.d;
                    code[s[2]]=z.d;
                    accept(key,code);
                }
            }
        }
    }

    void decode(std::vector<int>& c, const Code& code) const {
        for (int g=0; g<3; ++g)
            for (std::size_t i=0; i<group[g].position.size(); ++i)
                c[group[g].position[i]]=(1-2*parity)*(1-code[g][i]);
    }
};

// A nonzero difference modulo an integer proves a difference over Z.
// A = 1+x+x^2, B = 2-x+3x^2. The starting point is x=0.
std::array<I,7> test(const std::vector<int>& word, int r) {
    std::array<I,7> x{};
    for (int letter : word) {
        require(letter==1 || letter==-1);
        I a=(letter==1 ? 1 : 2), b=letter, d=(letter==1 ? 1 : 3);
        for (int j=r; j>=1; --j) {
            I v=(j==1 ? a : b*x[j-1]);
            for (int k=1; k<j-1; ++k) v+=d*x[k]*x[j-1-k];
            x[j]=(x[j]-v)%1000003;
            if (x[j]<0) x[j]+=1000003;
        }
    }
    return x;
}

struct Counts {
    I even=0, odd=0, filters=0, affine=0, survivors=0;

    void check(const std::vector<int>& c, int r) {
        ++filters;
        int n=static_cast<int>(c.size());
        int alt=0;
        Vec moments{};
        std::vector<int> free;
        for (int i=0; i<n; ++i) {
            require(-1<=c[i] && c[i]<=1);
            if (c[i]==0) free.push_back(i);
            alt+=(1-2*(i%2))*c[i];
            for (int k=0; k<r; ++k) moments[k]+=c[i]*binom(i,k);
        }
        require(moments==Vec{} && alt==(1<<r) && free.size()<=20);

        int m=static_cast<int>(free.size()), mid=m/2;
        std::vector<Vec> column(m);
        for (int i=0; i<m; ++i)
            for (int j=0; j<n; ++j) if (c[j]!=0)
                for (int k=1; k<=r-2; ++k)
                    column[i][k]+=c[j]*binom(n-2-std::min(free[i],j),k);

        auto sum=[&](int lo,int hi,int bits) {
            Vec v{};
            for (int i=lo; i<hi; ++i)
                v=(bits&(1<<(i-lo))) ? v+column[i] : v-column[i];
            return v;
        };
        std::unordered_multimap<Vec,int,Hash> table;
        for (int a=0; a<(1<<mid); ++a) table.emplace(sum(0,mid,a),a);
        for (int b=0; b<(1<<(m-mid)); ++b) {
            auto range=table.equal_range(Vec{}-sum(mid,m,b));
            for (auto it=range.first; it!=range.second; ++it) {
                ++affine;
                int bits=it->second+(b<<mid);
                auto u=c, v=c;
                for (int& x : v) x=-x;
                for (int i=0; i<m; ++i)
                    u[free[i]]=v[free[i]]=(bits&(1<<i)) ? 1 : -1;
                if (test(u,r)==test(v,r)) ++survivors;
            }
        }
    }
};

void run(int n, int r, std::array<I,4> expected) {
    Side even(n,r,0), odd(n,r,1);
    Counts cnt;
    int loss=(n+1)/2-(1<<(r-1));
    for (int a=0; a<=loss; ++a) for (int b=0; b<=loss-a; ++b) {
        std::array<int,3> e{a,b,loss-a-b}, o=e;
        bool possible=true;
        for (int g=0; g<3; ++g) {
            int m0=static_cast<int>(even.group[g].position.size());
            int m1=static_cast<int>(odd.group[g].position.size());
            o[g]+=m1-m0;
            if (e[g]>2*m0 || o[g]<0 || o[g]>2*m1) possible=false;
        }
        if (!possible) continue;

        std::unordered_multimap<Vec,Code,Hash> table;
        even.enumerate(e,[&](const Vec& key,const Code& code){
            ++cnt.even;
            table.emplace(key,code);
        });
        odd.enumerate(o,[&](const Vec& key,const Code& code){
            ++cnt.odd;
            auto range=table.equal_range(key);
            for (auto it=range.first; it!=range.second; ++it) {
                std::vector<int> c(n);
                even.decode(c,it->second);
                odd.decode(c,code);
                cnt.check(c,r);
            }
        });
    }
    std::cout << r << ' ' << n << ' ' << cnt.even << ' ' << cnt.odd
              << ' ' << cnt.filters << ' ' << cnt.affine << ' ' << cnt.survivors
              << std::endl;
    require(cnt.survivors==0);
    require((std::array<I,4>{cnt.even,cnt.odd,cnt.filters,cnt.affine}==expected));
}

int main() {
    std::cout << "r n even odd filters affine survivors\n";
    run(20,4,{4,4,0,0});
    run(41,5,{364,0,0,0});
    run(84,6,{10065534,10065534,394,3560});
}
