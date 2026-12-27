#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <set>
#include <cctype>
#include <utility>
#include <string>
#include <vector>
using namespace std;

struct Move { int from, to, promotion; };
struct Board {
    array<signed char,128> b{};
    int kings[2]={-1,-1};
    int side=1, rights=0, ep=-1, clock=0;
};
const int knight[]={33,31,18,14,-14,-18,-31,-33};
const int king[]={1,-1,16,-16,15,-15,17,-17};
bool valid(int s) { return s>=0 && s<128 && !(s&0x88); }
bool attacked(const Board& p,int s,int side) {
    for(int d:{15,17}) {
        int t=s-side*d;
        if(valid(t) && p.b[t]==side) return true;
    }
    for(int d:knight) if(valid(s+d) && p.b[s+d]==2*side) return true;
    for(int d:king) {
        int t=s+d,n=1;
        while(valid(t)) {
            int v=p.b[t];
            if(v) {
                if(v*side>0) {
                    int a=abs(v);
                    bool diagonal=abs(d)==15 || abs(d)==17;
                    if(a==5 || (a==6 && n==1) || (diagonal ? a==3 : a==4)) return true;
                }
                break;
            }
            t+=d; ++n;
        }
    }
    return false;
}
bool checked(const Board& p,int side) {
    return attacked(p,p.kings[side==1],-side);
}
Board play(const Board& p,Move m) {
    Board q=p;
    int piece=q.b[m.from], target=q.b[m.to];
    q.b[m.from]=0; q.b[m.to]=m.promotion ? m.promotion*p.side : piece;
    q.ep=-1;
    q.clock=(abs(piece)==1 || target) ? 0 : p.clock+1;
    if(abs(piece)==1) {
        if(m.to==p.ep && !target) q.b[m.to-16*p.side]=0;
        if(abs(m.to-m.from)==32) q.ep=(m.from+m.to)/2;
    }
    if(abs(piece)==6) {
        q.kings[p.side==1]=m.to;
        q.rights &= p.side==1 ? ~3 : ~12;
        if(abs(m.to-m.from)==2) {
            int rook=m.to>m.from ? m.from+3 : m.from-4;
            q.b[(m.from+m.to)/2]=q.b[rook]; q.b[rook]=0;
        }
    }
    const int squares[]={0,7,112,119};
    const int bits[]={2,1,8,4};
    for(int i=0;i<4;++i)
        if(m.from==squares[i] || m.to==squares[i]) q.rights &= ~bits[i];
    q.side=-p.side;
    return q;
}
vector<Move> legal(const Board& p, bool firstOnly=false) {
    vector<Move> moves;
    auto add=[&](int from,int to,int promotion) {
        Move m{from,to,promotion};
        Board q=play(p,m);
        if(!checked(q,p.side)) moves.push_back(m);
    };
    auto pawn=[&](int from,int to) {
        if(to/16==0 || to/16==7) for(int promotion:{5,4,3,2}) add(from,to,promotion);
        else add(from,to,0);
    };
    for(int s=0;s<128;++s) {
        if(firstOnly && !moves.empty()) return moves;
        if(!valid(s) || p.b[s]*p.side<=0) continue;
        int a=abs(p.b[s]);
        if(a==1) {
            int t=s+16*p.side;
            if(valid(t) && !p.b[t]) {
                pawn(s,t);
                int u=t+16*p.side;
                if(s/16==(p.side==1?1:6) && !p.b[u]) add(s,u,0);
            }
            for(int d:{15,17}) {
                t=s+d*p.side;
                if(valid(t) && (p.b[t]*p.side<0 || t==p.ep)) pawn(s,t);
            }
        } else {
            const int* dirs=a==2 ? knight : king;
            for(int i=0;i<8;++i) {
                int d=dirs[i];
                bool diagonal=abs(d)==15 || abs(d)==17;
                if(a==3 && !diagonal) continue;
                if(a==4 && diagonal) continue;
                int t=s+d;
                while(valid(t) && p.b[t]*p.side<=0) {
                    add(s,t,0);
                    if(p.b[t] || a==2 || a==6) break;
                    t+=d;
                }
            }
            int home=p.side==1 ? 4 : 116;
            if(a==6 && s==home && !checked(p,p.side)) {
                int shift=p.side==1 ? 0 : 2;
                if((p.rights&(1<<shift)) && p.b[s+3]==4*p.side && !p.b[s+1] && !p.b[s+2]) {
                    Board mid=play(p,{s,s+1,0});
                    if(!checked(mid,p.side)) add(s,s+2,0);
                }
                if((p.rights&(2<<shift)) && p.b[s-4]==4*p.side && !p.b[s-1] && !p.b[s-2] && !p.b[s-3]) {
                    Board mid=play(p,{s,s-1,0});
                    if(!checked(mid,p.side)) add(s,s-2,0);
                }
            }
        }
    }
    return moves;
}
uint64_t zobrist[128][13], misc[256];
uint64_t random64() {
    static uint64_t x=123456789;
    x+=0x9e3779b97f4a7c15ULL;
    uint64_t z=x;
    z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;
    z=(z^(z>>27))*0x94d049bb133111ebULL;
    return z^(z>>31);
}
uint64_t hashboard(const Board& p) {
    uint64_t h=misc[p.rights] ^ misc[16+p.ep+1] ^ misc[146+(p.side==1)] ^ (uint64_t(p.clock)*0x9e3779b97f4a7c15ULL);
    for(int s=0;s<128;++s) if(valid(s) && p.b[s]) h^=zobrist[s][p.b[s]+6];
    return h;
}
struct Entry { uint64_t key=0; int best=-1; signed char failed=-1, won=127; };
static Entry table[1<<19];
int attacker;
int encode(Move m) { return m.from | (m.to<<7) | (m.promotion<<14); }
bool mate(const Board& p,int depth) {
    bool attack=p.side==attacker;
    if(depth==0) return !attack && checked(p,p.side) && legal(p,true).empty();
    vector<Move> moves=legal(p);
    if(moves.empty()) return !attack && checked(p,p.side);
    if(!depth || p.clock>=100) return false;
    uint64_t key=hashboard(p);
    Entry saved=table[key&((1<<19)-1)];
    if(saved.key==key) {
        if(depth>=saved.won) return true;
        if(depth<=saved.failed) return false;
    }
    vector<pair<int,Move>> ordered;
    for(Move m:moves) {
        Board q=play(p,m);
        bool check=checked(q,q.side);
        if(attack && depth==1 && !check) continue;
        int score=(saved.key==key && saved.best==encode(m))*10000 + check*100 + abs(p.b[m.to])*10 + m.promotion;
        ordered.push_back({score,m});
    }
    sort(ordered.begin(),ordered.end(),[](const pair<int,Move>& a,const pair<int,Move>& b){return a.first>b.first;});
    bool result=!attack;
    int best=-1;
    for(auto item:ordered) {
        bool win=mate(play(p,item.second),depth-1);
        if(win==attack) { result=win; best=encode(item.second); break; }
    }
    Entry& e=table[key&((1<<19)-1)];
    if(e.key!=key) e=Entry{};
    e.key=key;
    if(best!=-1) e.best=best;
    if(result) e.won=min<int>(e.won,depth);
    else e.failed=max<int>(e.failed,depth);
    return result;
}
int main() {
    string position,turn,castling,enpassant;
    Board p;
    cin>>position>>turn>>castling>>enpassant>>p.clock;
    int rank=7,file=0;
    string pieces=" PNBRQK";
    for(char c:position) {
        if(c=='/') { --rank;file=0; }
        else if(c>='1' && c<='8') file+=c-'0';
        else {
            bool white=c>='A' && c<='Z';
            char upper=white ? c : c-'a'+'A';
            if(upper=='K') p.kings[white]=rank*16+file;
            p.b[rank*16+file++]=int(pieces.find(upper))*(white?1:-1);
        }
    }
    p.side=turn=="w" ? 1 : -1;
    for(char c:castling) {
        if(c=='K') p.rights|=1;
        if(c=='Q') p.rights|=2;
        if(c=='k') p.rights|=4;
        if(c=='q') p.rights|=8;
    }
    if(enpassant!="-") p.ep=(enpassant[1]-'1')*16+enpassant[0]-'a';
    for(auto& row:zobrist) for(auto& value:row) value=random64();
    for(auto& value:misc) value=random64();
    attacker=p.side;
    for(int n=1;n<=4;++n) if(mate(p,2*n-1)) { cout<<n<<'\n'; return 0; }
}
