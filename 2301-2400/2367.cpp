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
    array<int,128> b{};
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
    for(int s=0;s<128;++s) if(valid(s) && p.b[s]==6*side) return attacked(p,s,-side);
    return true;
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
vector<Move> legal(const Board& p) {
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
    set<string> positions;
    for(Move first:legal(p)) {
        Board q=play(p,first);
        for(Move second:legal(q)) {
            Board r=play(q,second);
            string key;
            for(int rank=0;rank<8;++rank)
                for(int file=0;file<8;++file)
                    key.push_back(char(r.b[rank*16+file]+6));
            key.push_back(char(r.rights));
            key.push_back(char(r.ep+1));
            positions.insert(key);
        }
    }
    cout<<positions.size()<<'\n';
    return 0;
}
