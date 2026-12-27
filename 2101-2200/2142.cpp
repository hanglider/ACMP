#pragma GCC optimize("O2")
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <ctime>
#include <climits>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <algorithm>
#include <numeric>
#include <random>
#include <functional>
#include <array>
#include <utility>
#include <tuple>
#include <queue>
#include <unordered_map>
#include <unordered_set>
using namespace std;
map<string,double> PRM;
double P(const string &k, double d) { auto it = PRM.find(k); return it == PRM.end() ? d : it->second; }
const double EPS = 1e-5;
int N, K, W, Dm[101][101], Xn[101][101], rawD[101][101], cl[302], dem[302], d[302][302];
double TL = 2.4, PC, PL;
int SEED = 1;
mt19937 rng;
double now() { return (double)clock() / CLOCKS_PER_SEC; }
inline double pen(double l, double p) { return l > W ? (l - W) * p : 0; }
struct Ind {
double pc, dis, exc;
bool feas;
vector<int> T, suc, pre;
vector<vector<int>> R;
multiset<pair<double, Ind *>> px;
double bf;
void eval() {
dis = exc = 0;
suc.assign(K + 1, 0), pre.assign(K + 1, 0);
for (auto &r : R) {
if (r.empty()) continue;
int l = 0, p = 0;
for (int i = 0; i < (int)r.size(); i++) {
int x = r[i];
dis += d[p][x], p = x, l += dem[x];
pre[x] = i ? r[i - 1] : 0;
suc[x] = i + 1 < (int)r.size() ? r[i + 1] : 0;
}
dis += d[p][0];
exc += max(0, l - W);
}
pc = dis + exc * PC;
feas = exc < EPS;
}
};
void split(Ind &I) {
vector<double> P(K + 1, 1e30);
vector<int> pr(K + 1, 0);
P[0] = 0;
for (int i = 0; i < K; i++) {
double l = 0, dd = 0;
for (int j = i + 1; j <= K; j++) {
int x = I.T[j - 1];
l += dem[x];
if (l > 1.5 * W && j > i + 1) break;
dd += j == i + 1 ? d[0][x] : d[I.T[j - 2]][x];
double c = P[i] + dd + d[x][0] + pen(l, PC);
if (c < P[j]) P[j] = c, pr[j] = i;
}
}
I.R.clear();
for (int j = K; j > 0; j = pr[j]) I.R.push_back(vector<int>(I.T.begin() + pr[j], I.T.begin() + j));
reverse(I.R.begin(), I.R.end());
I.eval();
}
struct Route;
struct Node {
bool dep;
int cour, pos, last;
Node *nx, *pv;
Route *rt;
double cl;
};
struct Route {
int id, nbC, last;
Node *dep;
double load, pen;
};
int NR, SPARE = 2;
Node CN[302], DS[302], DE[302];
Route RT[302];
vector<int> ord;
vector<vector<int>> cor;
set<int> emp;
int nbM, loopID;
bool done;
double PLS;
Node *U, *X, *V, *Y;
Route *rU, *rV;
int iU, iUp, iX, iXn, iV, iVp, iY, iYn;
double lU, lX, lV, lY;
bool intra;
void upd(Route *r) {
int pl = 0;
double l = 0;
Node *a = r->dep;
a->pos = 0, a->cl = 0;
bool f = 1;
while (!a->dep || f) {
a = a->nx, pl++;
a->pos = pl, l += dem[a->cour], a->cl = l;
f = 0;
}
r->load = l, r->pen = pen(l, PLS), r->nbC = pl - 1, r->last = nbM;
if (r->nbC == 0) emp.insert(r->id);
else emp.erase(r->id);
}
void ins(Node *u, Node *v) {
u->pv->nx = u->nx, u->nx->pv = u->pv;
v->nx->pv = u, u->pv = v, u->nx = v->nx, v->nx = u, u->rt = v->rt;
}
void swp(Node *u, Node *v) {
Node *vp = v->pv, *vs = v->nx, *up = u->pv, *us = u->nx;
Route *ru = u->rt, *rv = v->rt;
up->nx = v, us->pv = v, vp->nx = u, vs->pv = u;
u->pv = vp, u->nx = vs, v->pv = up, v->nx = us;
u->rt = rv, v->rt = ru;
}
void relink(Route *r, vector<Node *> &v) {
Node *a = r->dep;
for (Node *x : v) a->nx = x, x->pv = a, x->rt = r, a = x;
Node *e = &DE[r->id];
a->nx = e, e->pv = a;
}
void setU() {
rU = U->rt, X = U->nx, iXn = X->nx->cour, iUp = U->pv->cour, iU = U->cour, iX = X->cour;
lU = dem[iU], lX = dem[iX];
}
void setV() {
rV = V->rt, Y = V->nx, iYn = Y->nx->cour, iVp = V->pv->cour, iV = V->cour, iY = Y->cour;
lV = dem[iV], lY = dem[iY], intra = rU == rV;
}
void fin(bool both) {
nbM++, done = 0;
upd(rU);
if (both && !intra) upd(rV);
}
bool m1() {
double cU = d[iUp][iX] - d[iUp][iU] - d[iU][iX], cV = d[iV][iU] + d[iU][iY] - d[iV][iY];
if (!intra) {
if (cU + cV >= rU->pen + rV->pen) return 0;
cU += pen(rU->load - lU, PLS) - rU->pen, cV += pen(rV->load + lU, PLS) - rV->pen;
}
if (cU + cV > -EPS || iU == iY) return 0;
ins(U, V), fin(1);
return 1;
}
bool m2() {
if (U == Y || V == X || X->dep) return 0;
double cU = d[iUp][iXn] - d[iUp][iU] - d[iX][iXn], cV = d[iV][iU] + d[iX][iY] - d[iV][iY];
if (!intra) {
if (cU + cV >= rU->pen + rV->pen) return 0;
cU += pen(rU->load - lU - lX, PLS) - rU->pen, cV += pen(rV->load + lU + lX, PLS) - rV->pen;
}
if (cU + cV > -EPS) return 0;
ins(U, V), ins(X, U), fin(1);
return 1;
}
bool m3() {
if (U == Y || X == V || X->dep) return 0;
double cU = d[iUp][iXn] - d[iUp][iU] - d[iU][iX] - d[iX][iXn], cV = d[iV][iX] + d[iX][iU] + d[iU][iY] - d[iV][iY];
if (!intra) {
if (cU + cV >= rU->pen + rV->pen) return 0;
cU += pen(rU->load - lU - lX, PLS) - rU->pen, cV += pen(rV->load + lU + lX, PLS) - rV->pen;
}
if (cU + cV > -EPS) return 0;
ins(X, V), ins(U, X), fin(1);
return 1;
}
bool m4() {
if (iU == iVp || iU == iY) return 0;
double cU = d[iUp][iV] + d[iV][iX] - d[iUp][iU] - d[iU][iX], cV = d[iVp][iU] + d[iU][iY] - d[iVp][iV] - d[iV][iY];
if (!intra) {
if (cU + cV >= rU->pen + rV->pen) return 0;
cU += pen(rU->load + lV - lU, PLS) - rU->pen, cV += pen(rV->load + lU - lV, PLS) - rV->pen;
}
if (cU + cV > -EPS) return 0;
swp(U, V), fin(1);
return 1;
}
bool m5() {
if (U == V->pv || X == V->pv || U == Y || X->dep) return 0;
double cU = d[iUp][iV] + d[iV][iXn] - d[iUp][iU] - d[iX][iXn], cV = d[iVp][iU] + d[iX][iY] - d[iVp][iV] - d[iV][iY];
if (!intra) {
if (cU + cV >= rU->pen + rV->pen) return 0;
cU += pen(rU->load + lV - lU - lX, PLS) - rU->pen, cV += pen(rV->load + lU + lX - lV, PLS) - rV->pen;
}
if (cU + cV > -EPS) return 0;
swp(U, V), ins(X, U), fin(1);
return 1;
}
bool m6() {
if (X->dep || Y->dep || Y == U->pv || U == Y || X == V || V == X->nx) return 0;
double cU = d[iUp][iV] + d[iY][iXn] - d[iUp][iU] - d[iX][iXn], cV = d[iVp][iU] + d[iX][iYn] - d[iVp][iV] - d[iY][iYn];
if (!intra) {
if (cU + cV >= rU->pen + rV->pen) return 0;
cU += pen(rU->load + lV + lY - lU - lX, PLS) - rU->pen, cV += pen(rV->load + lU + lX - lV - lY, PLS) - rV->pen;
}
if (cU + cV > -EPS) return 0;
swp(U, V), swp(X, Y), fin(1);
return 1;
}
bool m7() {
if (U->pos > V->pos) return 0;
double c = d[iU][iV] + d[iX][iY] - d[iU][iX] - d[iV][iY];
if (c > -EPS || U->nx == V) return 0;
Node *a = X->nx;
X->pv = a, X->nx = Y;
while (a != V) {
Node *t = a->nx;
a->nx = a->pv, a->pv = t, a = t;
}
V->nx = V->pv, V->pv = U, U->nx = V, Y->pv = X;
fin(0);
return 1;
}
bool m8() {
double c = d[iU][iV] + d[iX][iY] - d[iU][iX] - d[iV][iY] - rU->pen - rV->pen;
if (c >= 0) return 0;
c += pen(U->cl + V->cl, PLS) + pen(rU->load + rV->load - U->cl - V->cl, PLS);
if (c > -EPS) return 0;
vector<Node *> A, B;
for (Node *a = rU->dep->nx; a != X; a = a->nx) A.push_back(a);
vector<Node *> t;
for (Node *a = rV->dep->nx; a != Y; a = a->nx) t.push_back(a);
for (int i = t.size() - 1; i >= 0; i--) A.push_back(t[i]);
t.clear();
for (Node *a = X; !a->dep; a = a->nx) t.push_back(a);
for (int i = t.size() - 1; i >= 0; i--) B.push_back(t[i]);
for (Node *a = Y; !a->dep; a = a->nx) B.push_back(a);
relink(rU, A), relink(rV, B), fin(1);
return 1;
}
bool m9() {
double c = d[iU][iY] + d[iV][iX] - d[iU][iX] - d[iV][iY] - rU->pen - rV->pen;
if (c >= 0) return 0;
c += pen(U->cl + rV->load - V->cl, PLS) + pen(V->cl + rU->load - U->cl, PLS);
if (c > -EPS) return 0;
vector<Node *> A, B;
for (Node *a = rU->dep->nx; a != X; a = a->nx) A.push_back(a);
for (Node *a = Y; !a->dep; a = a->nx) A.push_back(a);
for (Node *a = rV->dep->nx; a != Y; a = a->nx) B.push_back(a);
for (Node *a = X; !a->dep; a = a->nx) B.push_back(a);
relink(rU, A), relink(rV, B), fin(1);
return 1;
}
static inline Node *runEnd(Node *a, int &len) {
len = 1;
while (!a->nx->dep && cl[a->nx->cour] == cl[a->cour]) a = a->nx, len++;
return a;
}
bool m10() {  // relocate the run U..E (len >= 3) after V
int L;
Node *E = runEnd(U, L);
if (L < 3) return 0;
for (Node *a = U; ; a = a->nx) { if (a == V) return 0; if (a == E) break; }
if (V == U->pv) return 0;
int iEn = E->nx->cour;
double wr = E->cl - U->pv->cl;
double cU = d[iUp][iEn] - d[iUp][iU] - d[iU][iEn], cV = d[iV][iU] + d[iU][iY] - d[iV][iY];
if (!intra) {
if (cU + cV >= rU->pen + rV->pen) return 0;
cU += pen(rU->load - wr, PLS) - rU->pen, cV += pen(rV->load + wr, PLS) - rV->pen;
}
if (cU + cV > -EPS) return 0;
Node *nodes[302];
int n = 0;
for (Node *a = U; ; a = a->nx) { nodes[n++] = a; if (a == E) break; }
Node *p = V;
for (int i = 0; i < n; i++) ins(nodes[i], p), p = nodes[i];
fin(1);
return 1;
}
bool m11() {  // swap run U..E with run V..F (different routes, at least one run of length >= 3)
if (intra) return 0;
int LU, LV;
Node *E = runEnd(U, LU), *F = runEnd(V, LV);
if (LU < 3 && LV < 3) return 0;
int iEn = E->nx->cour, iFn = F->nx->cour;
double wu = E->cl - U->pv->cl, wv = F->cl - V->pv->cl;
double cU = d[iUp][iV] + d[iV][iEn] - d[iUp][iU] - d[iU][iEn], cV = d[iVp][iU] + d[iU][iFn] - d[iVp][iV] - d[iV][iFn];
if (cU + cV >= rU->pen + rV->pen) return 0;
cU += pen(rU->load + wv - wu, PLS) - rU->pen, cV += pen(rV->load + wu - wv, PLS) - rV->pen;
if (cU + cV > -EPS) return 0;
Node *up = U->pv, *en = E->nx, *vp = V->pv, *fn = F->nx;
up->nx = V, V->pv = up, F->nx = en, en->pv = F;
vp->nx = U, U->pv = vp, E->nx = fn, fn->pv = E;
for (Node *a = U; ; a = a->nx) { a->rt = rV; if (a == E) break; }
for (Node *a = V; ; a = a->nx) { a->rt = rU; if (a == F) break; }
fin(1);
return 1;
}
int RUNM = 1;
double XC[101], YC[101];
bool POLAR_OK = false;
int POLAR = 1;
void computeMDS() {
int m = N + 1;
static double B[101][101], D2[101][101];
double rm[101] = {0}, gm = 0;
for (int i = 0; i < m; i++) for (int j = 0; j < m; j++) D2[i][j] = (double)Dm[i][j] * Dm[i][j], rm[i] += D2[i][j] / m;
for (int i = 0; i < m; i++) gm += rm[i] / m;
for (int i = 0; i < m; i++) for (int j = 0; j < m; j++) B[i][j] = -0.5 * (D2[i][j] - rm[i] - rm[j] + gm);
double lam[2], vec[2][101];
mt19937 r2(12345);
for (int e = 0; e < 2; e++) {
double v[101], w[101];
for (int i = 0; i < m; i++) v[i] = (double)(r2() % 1000) / 1000 - 0.5;
for (int itr = 0; itr < 200; itr++) {
for (int i = 0; i < m; i++) { double a = 0; for (int j = 0; j < m; j++) a += B[i][j] * v[j]; w[i] = a; }
if (e == 1) { double p = 0; for (int i = 0; i < m; i++) p += vec[0][i] * w[i]; for (int i = 0; i < m; i++) w[i] -= p * vec[0][i]; }
double nr = 0; for (int i = 0; i < m; i++) nr += w[i] * w[i];
nr = sqrt(nr); if (nr < 1e-12) break;
for (int i = 0; i < m; i++) v[i] = w[i] / nr;
}
double l = 0; for (int i = 0; i < m; i++) { double a = 0; for (int j = 0; j < m; j++) a += B[i][j] * v[j]; l += v[i] * a; }
lam[e] = max(l, 0.0);
for (int i = 0; i < m; i++) vec[e][i] = v[i];
}
double err = 0, tot = 0;
for (int i = 0; i < m; i++) XC[i] = sqrt(lam[0]) * vec[0][i], YC[i] = sqrt(lam[1]) * vec[1][i];
for (int i = 0; i < m; i++) for (int j = i + 1; j < m; j++) err += fabs(hypot(XC[i] - XC[j], YC[i] - YC[j]) - Dm[i][j]), tot += Dm[i][j];
POLAR_OK = tot > 0 && err / tot < P("mdserr", 0.03);
if (P("v", 0)) fprintf(stderr, "mds: rel.err=%.4f polar=%d\n", tot > 0 ? err / tot : -1, (int)POLAR_OK);
}
int localOpt(vector<int> &v);
bool threeOpt(vector<int> &v) {
int n = v.size(), gain = 0, bi = 0, bj = 0, bk = 0, bt = 0;
if (n < 4) return false;
for (int i = 0; i < n - 2; ++i) {
int a = i ? v[i - 1] : 0, b = v[i];
for (int j = i + 1; j < n; ++j) {
int c = v[j - 1], e1 = v[j];
for (int k = j + 1; k <= n; ++k) {
int e = v[k - 1], f = k < n ? v[k] : 0;
int old = d[a][b] + d[c][e1] + d[e][f];
int val[4] = {
d[a][c] + d[b][e] + d[e1][f],
d[a][e1] + d[e][b] + d[c][f],
d[a][e1] + d[e][c] + d[b][f],
d[a][e] + d[e1][b] + d[c][f]
};
for (int t = 0; t < 4; ++t)
if (val[t] - old < gain) gain = val[t] - old, bi = i, bj = j, bk = k, bt = t;
}
}
}
if (!gain) return false;
vector<int> x(v.begin() + bi, v.begin() + bj), y(v.begin() + bj, v.begin() + bk), q;
if (bt == 0 || bt == 2) reverse(x.begin(), x.end());
if (bt == 0 || bt == 3) reverse(y.begin(), y.end());
q.insert(q.end(), v.begin(), v.begin() + bi);
if (bt == 0) q.insert(q.end(), x.begin(), x.end()), q.insert(q.end(), y.begin(), y.end());
else q.insert(q.end(), y.begin(), y.end()), q.insert(q.end(), x.begin(), x.end());
q.insert(q.end(), v.begin() + bk, v.end());
v.swap(q);
return true;
}
struct Insertions {
pair<int, int> best[3] = {{1000000000, -1}, {1000000000, -1}, {1000000000, -1}};
};
Insertions insertionOptions(int x, const vector<int> &v) {
Insertions out;
for (int j = 0; j <= (int)v.size(); ++j) {
int a = j ? v[j - 1] : 0, b = j < (int)v.size() ? v[j] : 0;
pair<int, int> z = {d[a][x] + d[x][b] - d[a][b], j};
for (int t = 0; t < 3; ++t) if (z < out.best[t]) swap(z, out.best[t]);
}
return out;
}
pair<int, int> insertionWithout(int x, const vector<int> &v, int removed, const Insertions &options) {
int a = removed ? v[removed - 1] : 0, b = removed + 1 < (int)v.size() ? v[removed + 1] : 0;
pair<int, int> ans = {d[a][x] + d[x][b] - d[a][b], removed};
for (auto z : options.best) {
if (z.second < 0 || z.second == removed || z.second == removed + 1) continue;
if (z.first < ans.first) ans = {z.first, z.second - (z.second > removed)};
}
return ans;
}
void strongImprove(vector<vector<int>> &routes, double penalty) {
if (P("strong", 1) == 0 || K > (int)P("strongk", 120) || K < 25) return;
int rounds = (int)P("strongrounds", 3);
for (int round = 0; round < rounds && now() < TL; ++round) {
for (auto &v : routes) {
if (v.size() > 70) continue;
localOpt(v);
if (P("three", 1))
for (int repeat = 0; repeat < 3 && now() < TL && threeOpt(v); ++repeat) localOpt(v);
}
if (P("star", 1) == 0) break;
vector<int> loads(routes.size());
for (int r = 0; r < (int)routes.size(); ++r) for (int x : routes[r]) loads[r] += dem[x];
double bestDelta = -EPS;
int ar = -1, br = -1, ax = 0, by = 0, ap = 0, bp = 0;
for (int r = 0; r < (int)routes.size(); ++r) {
auto &a = routes[r];
for (int s = r + 1; s < (int)routes.size(); ++s) {
auto &b = routes[s];
double oldPenalty = pen(loads[r], penalty) + pen(loads[s], penalty);
vector<Insertions> intoA(b.size()), intoB(a.size());
for (int i = 0; i < (int)a.size(); ++i) intoB[i] = insertionOptions(a[i], b);
for (int j = 0; j < (int)b.size(); ++j) intoA[j] = insertionOptions(b[j], a);
for (int i = 0; i < (int)a.size(); ++i) {
int x = a[i], pa = i ? a[i - 1] : 0, na = i + 1 < (int)a.size() ? a[i + 1] : 0;
int remx = d[pa][na] - d[pa][x] - d[x][na];
for (int j = 0; j < (int)b.size(); ++j) {
int y = b[j], pb = j ? b[j - 1] : 0, nb = j + 1 < (int)b.size() ? b[j + 1] : 0;
int remy = d[pb][nb] - d[pb][y] - d[y][nb];
double overload = pen(loads[r] - dem[x] + dem[y], penalty)
+ pen(loads[s] - dem[y] + dem[x], penalty) - oldPenalty;
auto ia = insertionWithout(y, a, i, intoA[j]);
auto ib = insertionWithout(x, b, j, intoB[i]);
double delta = remx + remy + ia.first + ib.first + overload;
if (delta < bestDelta) {
bestDelta = delta;
ar = r; br = s; ax = i; by = j; ap = ia.second; bp = ib.second;
}
}
}
}
}
if (ar < 0) break;
auto &a = routes[ar]; auto &b = routes[br];
int x = a[ax], y = b[by];
a.erase(a.begin() + ax); b.erase(b.begin() + by);
a.insert(a.begin() + ap, y); b.insert(b.begin() + bp, x);
}
}
void LS(Ind &I, double p, const vector<char> *dirty = nullptr) {
PLS = p;
nbM = 0, emp.clear();
NR = max((int)I.R.size() + SPARE, 1);
if (NR > K + 1) NR = K + 1;
for (int r = 0; r < NR; r++) {
Node *s = &DS[r], *e = &DE[r];
RT[r].id = r, RT[r].dep = s;
s->dep = e->dep = 1, s->cour = e->cour = 0, s->rt = e->rt = &RT[r];
s->pv = e, e->nx = s;
vector<Node *> v;
if (r < (int)I.R.size())
for (int x : I.R[r]) v.push_back(&CN[x]);
relink(&RT[r], v);
upd(&RT[r]);
if (dirty) RT[r].last = (r < (int)dirty->size() && (*dirty)[r]) ? 1 : 0;
}
for (int i = 1; i <= K; i++) CN[i].last = dirty ? 0 : -1;
if (dirty) nbM = 1;
shuffle(ord.begin(), ord.end(), rng);
for (int i = 1; i <= K; i++)
if (rng() % 20 == 0) shuffle(cor[i].begin(), cor[i].end(), rng);
done = 0;
for (loopID = dirty ? 1 : 0; !done; loopID++) {
if (loopID > 1) done = 1;
for (int u : ord) {
U = &CN[u];
int lt = U->last;
U->last = nbM;
for (int v : cor[u]) {
V = &CN[v];
if (loopID == 0 || max(U->rt->last, V->rt->last) > lt) {
setU(), setV();
if (m1() || m2() || m3()) continue;
if (iU <= iV && m4()) continue;
if (m5()) continue;
if (iU <= iV && m6()) continue;
if (RUNM && m10()) continue;
if (RUNM && iU <= iV && m11()) continue;
if (intra && m7()) continue;
if (!intra && (m8() || m9())) continue;
if (V->pv->dep) {
V = V->pv, setV();
if (m1() || m2() || m3()) continue;
if (RUNM && m10()) continue;
if (!intra && (m8() || m9())) continue;
}
}
}
if (loopID > 0 && !emp.empty()) {
setU();
V = RT[*emp.begin()].dep, setV();
if (m1() || m2() || m3() || m9()) continue;
if (RUNM && m10()) continue;
}
}
}
I.R.clear(), I.T.clear();
vector<vector<int>> Q;
for (int r = 0; r < NR; r++) {
vector<int> v;
for (Node *a = RT[r].dep->nx; !a->dep; a = a->nx) v.push_back(a->cour);
if (v.size()) Q.push_back(v);
}
strongImprove(Q, p);
if ((POLAR == 2 || (POLAR == 1 && POLAR_OK)) && !Q.empty()) {  // order routes by polar angle of their barycenter around the depot
vector<pair<double, int>> an;
for (int q = 0; q < (int)Q.size(); q++) {
double sx = 0, sy = 0;
for (int x : Q[q]) sx += XC[cl[x]] - XC[0], sy += YC[cl[x]] - YC[0];
an.push_back({atan2(sy, sx), q});
}
sort(an.begin(), an.end());
for (auto &a : an) I.R.push_back(Q[a.second]);
} else {
vector<char> u(Q.size(), 0);
int cur = 0;
for (int t = 0; t < (int)Q.size(); t++) {
int b = -1, bd = 1 << 30;
for (int q = 0; q < (int)Q.size(); q++)
if (!u[q]) {
int dd = min(d[cur][Q[q][0]], d[cur][Q[q].back()]);
if (dd < bd) bd = dd, b = q;
}
u[b] = 1;
if (d[cur][Q[b].back()] < d[cur][Q[b][0]]) reverse(Q[b].begin(), Q[b].end());
I.R.push_back(Q[b]), cur = Q[b].back();
}
}
for (auto &v : I.R) for (int x : v) I.T.push_back(x);
I.eval();
}
int MU = 12, LA = 20, NE = 4, NCL = 5;
int FQ[302][302];
vector<vector<int>> base;
vector<Ind *> PF, PI;
Ind *best = 0;
deque<bool> hist;
int HL = 100;
double bpd(Ind *a, Ind *b) {
int c = 0;
for (int j = 1; j <= K; j++) {
if (a->suc[j] != b->suc[j] && a->suc[j] != b->pre[j]) c++;
if (a->pre[j] == 0 && b->pre[j] != 0 && b->suc[j] != 0) c++;
}
return (double)c / K;
}
double avgC(Ind *a, int m) {
double s = 0;
int c = 0;
for (auto it = a->px.begin(); c < m && it != a->px.end(); ++it, c++) s += it->first;
return c ? s / c : 0;
}
void ubf(vector<Ind *> &P) {
int n = P.size();
if (n == 1) { P[0]->bf = 0; return; }
vector<pair<double, int>> rk;
for (int i = 0; i < n; i++) rk.push_back({-avgC(P[i], NCL), i});
sort(rk.begin(), rk.end());
for (int i = 0; i < n; i++) {
double dr = (double)i / (n - 1), fr = (double)rk[i].second / (n - 1);
P[rk[i].second]->bf = n <= NE ? fr : fr + (1.0 - (double)NE / n) * dr;
}
}
void rmWorst(vector<Ind *> &P) {
ubf(P);
int w = 1;
bool wc = 0;
double wb = -1;
for (int i = 1; i < (int)P.size(); i++) {
bool cl = avgC(P[i], 1) < 0.001;
if ((cl && !wc) || (cl == wc && P[i]->bf > wb)) w = i, wc = cl, wb = P[i]->bf;
}
Ind *x = P[w];
P.erase(P.begin() + w);
for (Ind *o : P) {
for (auto it = o->px.begin(); it != o->px.end(); ++it)
if (it->second == x) { o->px.erase(it); break; }
}
delete x;
}
namespace RoutePool {
using Mask = array<unsigned long long, 2>;
struct Hash {
size_t operator()(const Mask &m) const {
return (m[0] * 0x9e3779b97f4a7c15ULL) ^ (m[1] * 0xbf58476d1ce4e5b9ULL);
}
};
struct Entry { Mask mask; int cost; vector<int> route; };
vector<Entry> entries;
unordered_map<Mask, int, Hash> lookup;
bool enabled = false;
void collect(const Ind &individual) {
if (!enabled) return;
for (const auto &r : individual.R) {
if (r.empty()) continue;
Mask mask = {0, 0}; int cost = 0, load = 0, last = 0;
for (int x : r) {
mask[(x - 1) / 64] |= 1ULL << ((x - 1) % 64);
cost += d[last][x]; last = x; load += dem[x];
}
if (load > W) continue;
cost += d[last][0];
auto it = lookup.find(mask);
if (it != lookup.end()) {
auto &e = entries[it->second];
if (cost < e.cost) e.cost = cost, e.route = r;
} else if (entries.size() < 12000) {
lookup.emplace(mask, entries.size());
entries.push_back({mask, cost, r});
}
}
}
vector<vector<int>> recombine(const Ind &incumbent, double deadline) {
vector<vector<int>> answer = incumbent.R;
if (!enabled || entries.empty()) return answer;
vector<vector<int>> byNode(K);
vector<double> prices(K, 1e20);
for (int r = 0; r < (int)entries.size(); ++r) {
auto &e = entries[r];
for (int x : e.route) byNode[x - 1].push_back(r), prices[x - 1] = min(prices[x - 1], double(e.cost) / e.route.size());
}
for (auto &list : byNode) sort(list.begin(), list.end(), [&](int a, int b) {
return double(entries[a].cost) / entries[a].route.size() < double(entries[b].cost) / entries[b].route.size();
});
Mask all = {0, 0};
for (int i = 0; i < K; ++i) all[i / 64] |= 1ULL << (i % 64);
int bestCost = lround(incumbent.dis), visits = 0;
vector<int> chosen;
auto subset = [](Mask a, Mask b) { return !(a[0] & ~b[0]) && !(a[1] & ~b[1]); };
function<void(Mask, int)> dfs = [&](Mask remaining, int cost) {
if ((++visits & 255) == 0 && now() >= deadline) return;
if (cost >= bestCost || now() >= deadline) return;
if (!(remaining[0] | remaining[1])) {
bestCost = cost; answer.clear();
for (int r : chosen) answer.push_back(entries[r].route);
return;
}
auto found = lookup.find(remaining);
if (found != lookup.end() && cost + entries[found->second].cost < bestCost) {
bestCost = cost + entries[found->second].cost; answer.clear();
for (int r : chosen) answer.push_back(entries[r].route);
answer.push_back(entries[found->second].route);
}
double lower = 0;
int pivot = -1;
for (int i = 0; i < K; ++i) if ((remaining[i / 64] >> (i % 64)) & 1) {
lower += prices[i];
if (pivot < 0 || byNode[i].size() < byNode[pivot].size()) pivot = i;
}
if (cost + lower >= bestCost - 1e-7) return;
for (int r : byNode[pivot]) {
auto &e = entries[r];
if (cost + e.cost >= bestCost || !subset(e.mask, remaining)) continue;
chosen.push_back(r);
dfs({remaining[0] ^ e.mask[0], remaining[1] ^ e.mask[1]}, cost + e.cost);
chosen.pop_back();
if (now() >= deadline) return;
}
};
dfs(all, 0);
if (P("v", 0)) fprintf(stderr, "route pool: %zu routes, %d nodes, %.0f -> %d\n", entries.size(), visits, incumbent.dis, bestCost);
return answer;
}
}
bool add(Ind &I, bool uf) {
RoutePool::collect(I);
if (uf) {
hist.push_back(I.feas);
if ((int)hist.size() > HL) hist.pop_front();
}
vector<Ind *> &P = I.feas ? PF : PI;
Ind *x = new Ind(I);
x->px.clear();
for (Ind *o : P) {
double dd = bpd(x, o);
o->px.insert({dd, x}), x->px.insert({dd, o});
}
int pl = P.size();
while (pl > 0 && P[pl - 1]->pc > x->pc - EPS) pl--;
P.insert(P.begin() + pl, x);
if ((int)P.size() > MU + LA)
while ((int)P.size() > MU) rmWorst(P);
if (I.feas && (!best || I.pc < best->pc - EPS)) {
delete best;
best = new Ind(I);
best->px.clear();
return 1;
}
return 0;
}
Ind *tour() {
ubf(PF), ubf(PI);
int n = PF.size() + PI.size();
int a = rng() % n, b = rng() % n;
Ind *A = a < (int)PF.size() ? PF[a] : PI[a - PF.size()];
Ind *B = b < (int)PF.size() ? PF[b] : PI[b - PF.size()];
return A->bf < B->bf ? A : B;
}
void ox(Ind &C, Ind *a, Ind *b) {
vector<char> f(K + 1, 0);
C.T.assign(K, 0);
int s = rng() % K, e = rng() % K;
while (e == s && K > 1) e = rng() % K;
for (int i = s; i != (e + 1) % K; i = (i + 1) % K) C.T[i] = a->T[i], f[a->T[i]] = 1;
int j = (e + 1) % K;
for (int i = 1; i <= K; i++) {
int x = b->T[(e + i) % K];
if (!f[x]) C.T[j] = x, j = (j + 1) % K;
}
split(C);
}
void penal() {
if (hist.empty()) return;
double fr = 0;
for (bool b : hist) fr += b;
fr /= hist.size();
static double up = P("pup", 1.5), dn = P("pdn", 0.75);
if (fr < 0.15 && PC < 100000) PC = min(PC * up, 100000.0);
else if (fr > 0.25 && PC > 0.1) PC = max(PC * dn, 0.1);
for (Ind *x : PI) x->pc = x->dis + x->exc * PC;
sort(PI.begin(), PI.end(), [](Ind *a, Ind *b) { return a->pc < b->pc; });
}
void refresh() {
int m = min((int)PF.size(), 12);
if (m < 3) return;
memset(FQ, 0, sizeof FQ);
for (int t = 0; t < m; t++)
for (auto &r : PF[t]->R)
for (int i = 0; i + 1 < (int)r.size(); i++) FQ[r[i]][r[i + 1]]++, FQ[r[i + 1]][r[i]]++;
for (int i = 1; i <= K; i++) {
vector<char> in(K + 1, 0);
cor[i] = base[i];
for (int j : base[i]) in[j] = 1;
vector<pair<int, int>> f;
for (int j = 1; j <= K; j++)
if (FQ[i][j] && !in[j]) f.push_back({-FQ[i][j], j});
sort(f.begin(), f.end());
for (int t = 0; t < min((int)P("fq", 12), (int)f.size()); t++) cor[i].push_back(f[t].second);
}
}
static long long rawCost(const vector<int> &q) { long long c = 0; int p = 0; for (int x : q) c += rawD[p][x], p = x; return c + rawD[p][0]; }
static void rawPolish(vector<int> &q) {
int n = q.size();
bool imp = true;
while (imp) {
imp = false;
for (int i = 0; i < n - 1 && !imp; i++)
for (int j = i + 1; j < n && !imp; j++) {
int a = i ? q[i - 1] : 0, b = q[i], c = q[j], e = j + 1 < n ? q[j + 1] : 0;
if (rawD[a][c] + rawD[b][e] < rawD[a][b] + rawD[c][e]) reverse(q.begin() + i, q.begin() + j + 1), imp = true;
}
for (int len = 1; len <= 3 && !imp; len++)
for (int i = 0; i + len <= n && !imp; i++) {
vector<int> seg(q.begin() + i, q.begin() + i + len), rest;
for (int t = 0; t < n; t++) if (t < i || t >= i + len) rest.push_back(q[t]);
long long cur = rawCost(q);
for (int j = 0; j <= (int)rest.size() && !imp; j++)
for (int o = 0; o < 2 && !imp; o++) {
vector<int> cand = rest, sg = seg;
if (o) reverse(sg.begin(), sg.end());
cand.insert(cand.begin() + j, sg.begin(), sg.end());
if (rawCost(cand) < cur) q = cand, imp = true;
}
}
}
}
void printClean(vector<vector<int>> &R) {
int m = 0;
for (auto &v : R) m += !v.empty();
printf("%d\n\n", m);
long long tot = 0;
for (auto &v : R) {
if (v.empty()) continue;
vector<int> seq;
vector<vector<int>> byc(N + 1);
for (int x : v) { if (byc[cl[x]].empty()) seq.push_back(cl[x]); byc[cl[x]].push_back(x); }
rawPolish(seq);
int sw = 0;
bool first = true;
for (int c : seq) for (int x : byc[c]) printf(first ? "%d" : " %d", x), sw += dem[x], first = false;
printf("\n%d\n0", sw);
for (int c : seq) printf(" %d", c);
long long e = rawCost(seq);
tot += e;
printf(" 0\n%lld\n\n", e);
}
printf("%lld\n", tot);
}
void printSol(vector<vector<int>> &R, long long expect) {
if (K > 100 && P("clean", 0) > 0) { printClean(R); return; }
int m = 0;
for (auto &v : R) m += !v.empty();
printf("%d\n\n", m);
long long tot = 0;
for (auto &v : R) {
if (v.empty()) continue;
int sw = 0, p = 0, e = 0;
for (int i = 0; i < (int)v.size(); i++) printf(i ? " %d" : "%d", v[i]), sw += dem[v[i]];
printf("\n%d\n0", sw);
vector<int> u = v;
u.push_back(0);
for (int x : u) {
int q = cl[x];
e += Dm[p][q];
while (p != q) p = Xn[p][q], printf(" %d", p);
}
tot += e;
printf("\n%d\n\n", e);
}
printf("%lld\n", tot);
if (expect >= 0 && tot != expect) fprintf(stderr, "MISMATCH %lld vs %lld\n", tot, expect);
}
bool exactSolve() {
int KX = (int)P("kx", 18);
if (K > KX) return 0;
vector<int> cls;
for (int i = 1; i <= K; i++) if (find(cls.begin(), cls.end(), cl[i]) == cls.end()) cls.push_back(cl[i]);
int m = cls.size(), M = 1 << m;
vector<int> ci(K + 1);
for (int i = 1; i <= K; i++) ci[i] = find(cls.begin(), cls.end(), cl[i]) - cls.begin();
const int INF = 1 << 29;
vector<int> h((size_t)M * m, INF), g(M, 0), gj(M, -1);
for (int j = 0; j < m; j++) h[(size_t)(1 << j) * m + j] = Dm[0][cls[j]];
for (int S = 1; S < M; S++) {
int best = INF, bj = -1;
for (int j = 0; j < m; j++) if (S >> j & 1) {
int v = h[(size_t)S * m + j];
if (v >= INF) continue;
if (v + Dm[cls[j]][0] < best) best = v + Dm[cls[j]][0], bj = j;
for (int t = 0; t < m; t++) if (!(S >> t & 1)) {
int nv = v + Dm[cls[j]][cls[t]];
int &ref = h[(size_t)(S | 1 << t) * m + t];
if (nv < ref) ref = nv;
}
}
g[S] = best, gj[S] = bj;
}
int F = 1 << K;
vector<int> sw(F, 0), cm(F, 0), f(F, INF), ch(F, 0);
for (int S = 1; S < F; S++) { int b = __builtin_ctz(S); sw[S] = sw[S ^ 1 << b] + dem[b + 1]; cm[S] = cm[S ^ 1 << b] | 1 << ci[b + 1]; }
f[0] = 0;
for (int mask = 1; mask < F; mask++) {
int lb = mask & -mask, rest = mask ^ lb, best = INF, bs = 0;
for (int sub = rest;; sub = (sub - 1) & rest) {
int S = sub | lb;
if (sw[S] <= W) { int v = g[cm[S]] + f[mask ^ S]; if (v < best) best = v, bs = S; }
if (!sub) break;
}
f[mask] = best, ch[mask] = bs;
}
vector<vector<int>> R;
for (int mask = F - 1; mask;) {
int S = ch[mask];
vector<int> ordc;
int cs = cm[S], j = gj[cs];
while (cs) {
ordc.push_back(j);
int pS = cs ^ 1 << j, pj = -1, bv = INF;
if (pS) for (int t = 0; t < m; t++) if (pS >> t & 1) {
int v = h[(size_t)pS * m + t] + Dm[cls[t]][cls[j]];
if (v < bv) bv = v, pj = t;
}
cs = pS, j = pj;
}
reverse(ordc.begin(), ordc.end());
vector<int> r;
for (int c : ordc) for (int i = 1; i <= K; i++) if (S >> (i - 1) & 1 && ci[i] == c) r.push_back(i);
R.push_back(r);
mask ^= S;
}
printSol(R, f[F - 1]);
return 1;
}
int localOpt(vector<int> &v) {
int n = v.size();
if (n < 2) { int p = 0, t = 0; for (int x : v) t += d[p][x], p = x; return t + d[p][0]; }
vector<int> r(n + 2);
r[0] = 0, r[n + 1] = 0;
for (int i = 0; i < n; i++) r[i + 1] = v[i];
bool imp = true;
int guard = 0;
while (imp && guard++ < 50) {
imp = false;
for (int i = 1; i <= n - 1; i++)
for (int j = i + 1; j <= n; j++) {
int dl = d[r[i - 1]][r[j]] + d[r[i]][r[j + 1]] - d[r[i - 1]][r[i]] - d[r[j]][r[j + 1]];
if (dl < 0) { reverse(r.begin() + i, r.begin() + j + 1); imp = true; }
}
for (int l = 1; l <= 3 && l < n; l++)
for (int i = 1; i + l - 1 <= n; i++) {
int a = r[i - 1], b = r[i], e = r[i + l - 1], f = r[i + l];
int rem = d[a][f] - d[a][b] - d[e][f];
for (int j = 0; j <= n; j++) {
if (j >= i - 1 && j <= i + l - 1) continue;
int p = r[j], q = r[j + 1];
int ins1 = d[p][b] + d[e][q] - d[p][q], ins2 = d[p][e] + d[b][q] - d[p][q];
int best = min(ins1, ins2);
if (rem + best < 0) {
vector<int> seg(r.begin() + i, r.begin() + i + l);
if (ins2 < ins1) reverse(seg.begin(), seg.end());
r.erase(r.begin() + i, r.begin() + i + l);
int jj = j > i ? j - l : j;
r.insert(r.begin() + jj + 1, seg.begin(), seg.end());
imp = true;
goto next;
}
}
}
next:;
}
for (int i = 0; i < n; i++) v[i] = r[i + 1];
int p = 0, t = 0;
for (int x : v) t += d[p][x], p = x;
return t + d[p][0];
}
vector<int> tspILS(vector<int> v, double tEnd) {
int best = localOpt(v), n = v.size();
vector<int> B = v, cur = v;
int curc = best;
long long it = 0;
while (true) {
if (!(it++ & 15) && now() > tEnd) break;
vector<int> t = cur;
if (n >= 8) {  // double bridge
int a = 1 + rng() % (n / 4), b = a + 1 + rng() % (n / 4), c = b + 1 + rng() % (n / 4);
vector<int> u;
u.insert(u.end(), t.begin(), t.begin() + a);
u.insert(u.end(), t.begin() + c, t.end());
u.insert(u.end(), t.begin() + b, t.begin() + c);
u.insert(u.end(), t.begin() + a, t.begin() + b);
t = u;
} else {
int i = rng() % n, j = rng() % n;
if (i > j) swap(i, j);
reverse(t.begin() + i, t.begin() + j + 1);
}
int c = localOpt(t);
if (c <= curc) { cur = t, curc = c; if (c < best) best = c, B = t; }
else if (rng() % 100 < 2) cur = t, curc = c;  // occasional uphill acceptance
}
if (P("v", 0)) fprintf(stderr, "ils: best=%d iters=%lld\n", best, it);
return B;
}
double LGT[65536];
long long sisrCost(vector<vector<int>> &R) {
long long z = 0;
for (auto &v : R) { int p = 0; for (int x : v) z += d[p][x], p = x; z += d[p][0]; }
return z;
}
vector<vector<int>> sisr(vector<vector<int>> R0, double tEnd, double T0, double T1) {
vector<vector<int>> R;
for (auto &v : R0) if (!v.empty()) R.push_back(v);
vector<int> L(R.size(), 0), rt(K + 1, 0), rm(K + 1, 0), ps(K + 1, 0);
for (int q = 0; q < (int)R.size(); q++) for (int i = 0; i < (int)R[q].size(); i++) L[q] += dem[R[q][i]], rt[R[q][i]] = q, ps[R[q][i]] = i;
int NBI = (int)P("nb", 0);
static vector<int> NI[302];
for (int i = 1; i <= K; i++) {
NI[i].clear();
for (int x = 1; x <= K; x++) NI[i].push_back(x);
sort(NI[i].begin(), NI[i].end(), [&](int a, int b) { return d[i][a] < d[i][b]; });
}
auto rc = [&](vector<int> &v) { int t = 0, p = 0; for (int x : v) t += d[p][x], p = x; return t + d[p][0]; };
long long z = sisrCost(R), y = z;
vector<vector<int>> B = R;
double tStart = now(), T = T0, ER = P("er", 0);
int LO = (int)P("lo", 0);
double sm = min(10.0, (double)K / R.size()), km = 40 / (1 + sm) - 1;
vector<pair<int, vector<int>>> U;
vector<int> A, G;
long long it = 0, nNew = 0, nAcc = 0, nBest = 0, nEj = 0;
int EJ = (int)P("ej", 0), ORD = (int)P("ord", 0), PL = (int)P("pl", -1), PLG = (int)P("plg", 20), EJM = (int)P("ejm", 0), AB = (int)P("ab", 0);
long long nPol = 0, nAbort = 0;
vector<char> touched, inA(K + 1, 0);
for (;; it++) {
if (!(it & 63)) {
double e = now();
if (e > tEnd) break;
T = T0 * pow(T1 / T0, (e - tStart) / max(1e-9, tEnd - tStart));
}
long long C = z;
U.clear(), A.clear(), G.clear();
auto sv = [&](int q) { for (auto &u : U) if (u.first == q) return; U.push_back({q, R[q]}); };
int ks = rng() % 65536 * km / 65536 + 1, x0 = rng() % K + 1;
if (ER > 0 && (rng() % 1000) < ER * 1000) {  // empty a whole route (prefer a lightly loaded one)
int q = rt[x0];
for (int t = 0; t < 3; t++) { int q2 = rt[rng() % K + 1]; if (L[q2] < L[q]) q = q2; }
sv(q);
C -= rc(R[q]);
for (int x : R[q]) A.push_back(x), rm[x] = 1;
R[q].clear(), L[q] = 0, G.push_back(q);
} else
for (int x : NI[x0]) {
if ((int)G.size() >= ks) break;
int q = rt[x];
if (rm[x] || find(G.begin(), G.end(), q) != G.end()) continue;
sv(q);
vector<int> &v = R[q];
int l = 1 + rng() % max(1, min((int)v.size(), (int)sm)), p = find(v.begin(), v.end(), x) - v.begin();
int lo = max(0, p - l + 1), a = lo + rng() % (min(p, (int)v.size() - l) - lo + 1), f = rc(v);
for (int i = a; i < a + l; i++) A.push_back(v[i]), rm[v[i]] = 1, L[q] -= dem[v[i]];
v.erase(v.begin() + a, v.begin() + a + l);
if (NBI > 0) for (int i = a; i < (int)v.size(); i++) ps[v[i]] = i;
C += rc(v) - f, G.push_back(q);
}
int h = rng() % 11;
if (ORD == 1) h = 4;
if (h < 4) shuffle(A.begin(), A.end(), rng);
else if (h < 8) sort(A.begin(), A.end(), [&](int a, int b) { return dem[a] > dem[b]; });
else if (h < 10) sort(A.begin(), A.end(), [&](int a, int b) { return d[0][a] > d[0][b]; });
else sort(A.begin(), A.end(), [&](int a, int b) { return d[0][a] < d[0][b]; });
int ejLeft = EJ;
bool aborted = false;
if (EJM == 1) { touched.assign(R.size() + 1, 0); for (auto &u : U) touched[u.first] = 1; for (int x : A) inA[x] = 1; }
for (size_t ai = 0; ai < A.size(); ai++) {
int x = A[ai];
int bq = -1, bp = 0, bd = 2 * d[0][x];
bool anyFit = false;
rm[x] = 0;
const int *dx = d[x];
if (NBI > 0) {
int cnt = 0;
for (int y : NI[x]) {
if (cnt >= NBI) break;
if (y == x || rm[y]) continue;
cnt++;
int q = rt[y];
if (L[q] + dem[x] > W) continue;
vector<int> &v = R[q];
int i = ps[y], sz = v.size();
int p = i ? v[i - 1] : 0, nc = i + 1 < sz ? v[i + 1] : 0;
int d1 = dx[p] + dx[y] - d[p][y], d2 = dx[y] + dx[nc] - d[y][nc];
if (d1 < bd && (rng() & 127)) bd = d1, bq = q, bp = i;
if (d2 < bd && (rng() & 127)) bd = d2, bq = q, bp = i + 1;
}
} else
for (int q = 0; q < (int)R.size(); q++) {
if (L[q] + dem[x] > W || R[q].empty()) continue;
anyFit = true;
vector<int> &v = R[q];
int p = 0, sz = v.size();
for (int i = 0; i <= sz; i++) {
int nc = i < sz ? v[i] : 0, dd = dx[p] + dx[nc] - d[p][nc];
if (dd < bd && (rng() & 127)) bd = dd, bq = q, bp = i;
p = nc;
}
}
if (bq < 0 && ejLeft > 0) {  // ejection: put x into a route after removing a lighter item y, reinsert y later
int eq = -1, ey = -1, ep = 0, ed = bd;
for (int q = 0; q < (int)R.size(); q++) {
vector<int> &v = R[q];
int sz = v.size();
if (sz == 0 || L[q] + dem[x] <= W) continue;
if (EJM == 1 && !touched[q]) continue;
int need = L[q] + dem[x] - W;
for (int j = 0; j < sz; j++) {
int y = v[j];
if (dem[y] < need || dem[y] >= dem[x]) continue;
if (EJM == 1 && !inA[y]) continue;
int pj = j ? v[j - 1] : 0, nj = j + 1 < sz ? v[j + 1] : 0;
int rem = d[pj][nj] - d[pj][y] - d[y][nj];
int p = 0;
for (int i = 0; i <= sz; i++) {
if (i == j) continue;
int nc = i < sz ? v[i] : 0;
if (nc == y) nc = i + 1 < sz ? v[i + 1] : 0;
int dd = rem + dx[p] + dx[nc] - d[p][nc];
if (dd < ed) ed = dd, eq = q, ey = j, ep = i;
p = nc;
if (i + 1 == j) { /* skip y as predecessor: p stays nc which is v[i] */ }
}
}
}
if (eq >= 0) {
nEj++;
ejLeft--;
sv(eq);
vector<int> &v = R[eq];
int y = v[ey];
v.erase(v.begin() + ey);
if (ep > ey) ep--;
v.insert(v.begin() + ep, x);
L[eq] += dem[x] - dem[y];
C += ed;
rm[y] = 1;
A.push_back(y);
if (EJM == 1) inA[y] = 0;  // an item may be ejected only once per iteration
if (NBI > 0) { rt[x] = eq; for (int i = 0; i < (int)v.size(); i++) ps[v[i]] = i; }
continue;
}
}
if (bq < 0 && !anyFit && AB) { aborted = true; nAbort++; break; }
if (bq < 0) {
nNew++;
bq = find_if(R.begin(), R.end(), [](vector<int> &v) { return v.empty(); }) - R.begin();
if (bq == (int)R.size()) R.push_back({}), L.push_back(0);
}
sv(bq);
R[bq].insert(R[bq].begin() + bp, x), L[bq] += dem[x], C += bd;
if (NBI > 0) { rt[x] = bq; for (int i = bp; i < (int)R[bq].size(); i++) ps[R[bq][i]] = i; }
}
if (EJM == 1) for (int x : A) inA[x] = 0;
if (aborted) {
for (int x : A) rm[x] = 0;
for (auto &u : U) {
R[u.first].swap(u.second), L[u.first] = 0;
for (int i = 0; i < (int)R[u.first].size(); i++) { int x = R[u.first][i]; L[u.first] += dem[x], rt[x] = u.first, ps[x] = i; }
}
continue;
}
if (PL > 0) {  // localized polish: relocate/swap each reinserted item among its nearest items
for (auto &u : U) { int q = u.first; for (int i = 0; i < (int)R[q].size(); i++) rt[R[q][i]] = q, ps[R[q][i]] = i; }
for (int pass = 0; pass < PL; pass++) {
bool any = false;
for (size_t ai = 0; ai < A.size(); ai++) {
int x = A[ai], q = rt[x];
int i = ps[x], sz = R[q].size();
if (i >= sz || R[q][i] != x) continue;
int p = i ? R[q][i - 1] : 0, n = i + 1 < sz ? R[q][i + 1] : 0;
int remx = d[p][n] - d[p][x] - d[x][n];
int bestg = 0, bt = 0, br = -1, bpos = 0, by = -1, cnt = 0;
for (int y : NI[x]) {
if (y == x) continue;
if (++cnt > PLG) break;
int r = rt[y], j = ps[y], wz = R[r].size();
if (j >= wz || R[r][j] != y) continue;
int py = j ? R[r][j - 1] : 0, ny = j + 1 < wz ? R[r][j + 1] : 0;
if (r != q) {
if (L[r] + dem[x] <= W) {
int g = remx + d[y][x] + d[x][ny] - d[y][ny];
if (g < bestg) bestg = g, bt = 1, br = r, bpos = j + 1, by = y;
g = remx + d[py][x] + d[x][y] - d[py][y];
if (g < bestg) bestg = g, bt = 1, br = r, bpos = j, by = y;
}
if (L[q] - dem[x] + dem[y] <= W && L[r] - dem[y] + dem[x] <= W) {
int g = (d[p][y] + d[y][n] - d[p][x] - d[x][n]) + (d[py][x] + d[x][ny] - d[py][y] - d[y][ny]);
if (g < bestg) bestg = g, bt = 2, br = r, bpos = j, by = y;
}
} else {
if (y == p || y == n) continue;
int g = remx + d[y][x] + d[x][ny] - d[y][ny];
if (g < bestg) bestg = g, bt = 3, br = r, bpos = j + 1, by = y;
g = remx + d[py][x] + d[x][y] - d[py][y];
if (g < bestg) bestg = g, bt = 3, br = r, bpos = j, by = y;
}
}
if (bt == 0) continue;
any = true, nPol++;
sv(q), sv(br);
vector<int> &v = R[q];
if (bt == 1) {
v.erase(v.begin() + i), L[q] -= dem[x];
vector<int> &w = R[br];
w.insert(w.begin() + bpos, x), L[br] += dem[x];
for (int t = 0; t < (int)v.size(); t++) ps[v[t]] = t;
for (int t = 0; t < (int)w.size(); t++) rt[w[t]] = br, ps[w[t]] = t;
} else if (bt == 2) {
vector<int> &w = R[br];
v[i] = by, w[bpos] = x;
L[q] += dem[by] - dem[x], L[br] += dem[x] - dem[by];
rt[by] = q, ps[by] = i, rt[x] = br, ps[x] = bpos;
} else {
v.erase(v.begin() + i);
int pos = bpos > i ? bpos - 1 : bpos;
v.insert(v.begin() + pos, x);
for (int t = 0; t < (int)v.size(); t++) ps[v[t]] = t;
}
C += bestg;
}
if (!any) break;
}
}
if (LO == 1)
for (auto &u : U) { int before = rc(R[u.first]); if (!R[u.first].empty()) C += localOpt(R[u.first]) - before; }
if (C < z + T * LGT[rng() & 65535]) {
nAcc++;
if (LO == 2)
for (auto &u : U) { int before = rc(R[u.first]); if (!R[u.first].empty()) C += localOpt(R[u.first]) - before; }
z = C;
for (auto &u : U) { int q = u.first; for (int i = 0; i < (int)R[q].size(); i++) rt[R[q][i]] = q, ps[R[q][i]] = i; }
if (z < y) y = z, B = R, nBest++;
} else
for (auto &u : U) {
R[u.first].swap(u.second), L[u.first] = 0;
for (int i = 0; i < (int)R[u.first].size(); i++) { int x = R[u.first][i]; L[u.first] += dem[x], rt[x] = u.first, ps[x] = i; }
}
}
if (P("v", 0)) fprintf(stderr, "sisr: start=%lld end=%lld iters=%lld newTrip=%lld (%.1f%%) ej=%lld abort=%lld pol=%lld accepted=%lld (%.1f%%) best=%lld\n", sisrCost(R0), y, it, nNew, 100.0 * nNew / max(1LL, it), nEj, nAbort, nPol, nAcc, 100.0 * nAcc / max(1LL, it), nBest);
return B;
}
namespace SA {
int k, pv[600], nx[600], tr[600], ld[300], bn[600], ps[600], pf[600], w[600], c[600];
vector<int> I[101], NB[101];
inline void up(int t) {
int i = 0, q = 0;
for (int g = nx[k + t]; g != k + t; g = nx[g]) ps[g] = ++i, q += w[g], pf[g] = q, tr[g] = t;
ld[t] = q;
}
inline unsigned r() { return rng(); }
vector<vector<int>> run(vector<vector<int>> R0, double tEnd, double T0, double T1) {
k = K;
for (int x = 0; x < k; x++) w[x] = dem[x + 1], c[x] = cl[x + 1];
for (int i = 0; i <= N; i++) I[i].clear(), NB[i].clear();
for (int x = 0; x < k; x++) I[c[x]].push_back(x);
for (int i = 1; i <= N; i++) {
for (int j = 1; j <= N; j++) if (I[j].size()) NB[i].push_back(j);
sort(NB[i].begin(), NB[i].end(), [&](int a, int b) { return Dm[i][a] < Dm[i][b]; });
if (NB[i].size() > 10) NB[i].resize(10);
}
for (int t = 0; t < k; t++) pv[k + t] = nx[k + t] = k + t, tr[k + t] = t, ld[t] = 0;
w[k] = 0, c[k] = 0;  // sentinel maps to depot (c index k used for sentinels via c[]? no: use cc())
int t = 0;
for (auto &v : R0) {
if (v.empty()) continue;
for (int x1 : v) { int x = x1 - 1, e = pv[k + t]; nx[e] = x, pv[x] = e, nx[x] = k + t, pv[k + t] = x; }
t++;
}
for (int q = 0; q < k; q++) up(q);
auto cc = [&](int x) { return x < k ? c[x] : 0; };
long long z = 0;
for (int x = 0; x < 2 * k; x++) z += Dm[cc(pv[x])][cc(x)];
long long y = z;
memcpy(bn, nx, sizeof nx);
double T = T0, tStart = now();
auto Sq = [&](long long x) { return 100.0 * x * x / W / W; };
for (long long it = 0;; it++) {
if (!(it & 1023)) {
double e = now();
if (e > tEnd) break;
T = T0 * pow(T1 / T0, (e - tStart) / max(1e-9, tEnd - tStart));
}
int x = r() % k, m = r() % 8, a = tr[x], v, d;
if (r() % 16 == 0) v = k + r() % k;
else {
vector<int> &V = NB[c[x]], &J = I[V[r() % V.size()]];
v = J[r() % J.size()];
}
if (v == x) continue;
int b = tr[v];
if (m < 4) {
int e = x, Y = m & 1 ? pv[v] : v;
if (r() & 1) {
while (pv[x] < k && c[pv[x]] == c[x]) x = pv[x];
while (nx[e] < k && c[nx[e]] == c[e]) e = nx[e];
} else
for (int i = r() % 3; i > 0 && nx[e] < k; i--) e = nx[e];
int p = pv[x], q = nx[e], Z = nx[Y], h = r() & 1, sw = pf[e] - pf[x] + w[x];
if (Y == p || (b == a && Y < k && ps[Y] >= ps[x] && ps[Y] <= ps[e]) || (b != a && ld[b] + sw > W)) continue;
int F = h ? e : x, H = h ? x : e;
d = Dm[cc(p)][cc(q)] - Dm[cc(p)][cc(x)] - Dm[cc(e)][cc(q)] + Dm[cc(Y)][cc(F)] + Dm[cc(H)][cc(Z)] - Dm[cc(Y)][cc(Z)];
double E = d - (b != a ? Sq(ld[b] + sw) - Sq(ld[b]) + Sq(ld[a] - sw) - Sq(ld[a]) : 0);
if (E > 0 && E > T * LGT[r() & 65535]) continue;
int S[300], l = 0;
for (int g = x;; g = nx[g]) { S[l++] = g; if (g == e) break; }
nx[p] = q, pv[q] = p;
if (h) reverse(S, S + l);
for (int i = 0; i < l; i++) nx[Y] = S[i], pv[S[i]] = Y, Y = S[i];
nx[Y] = Z, pv[Z] = Y;
up(a);
if (b != a) up(b);
} else if (m < 6) {
if (v >= k || nx[x] == v || nx[v] == x || (a != b && (ld[a] - w[x] + w[v] > W || ld[b] - w[v] + w[x] > W))) continue;
int pa = pv[x], qa = nx[x], pb = pv[v], qb = nx[v];
d = Dm[cc(pa)][cc(v)] + Dm[cc(v)][cc(qa)] - Dm[cc(pa)][cc(x)] - Dm[cc(x)][cc(qa)] + Dm[cc(pb)][cc(x)] + Dm[cc(x)][cc(qb)] - Dm[cc(pb)][cc(v)] - Dm[cc(v)][cc(qb)];
double E = d - (a != b ? Sq(ld[a] - w[x] + w[v]) - Sq(ld[a]) + Sq(ld[b] - w[v] + w[x]) - Sq(ld[b]) : 0);
if (E > 0 && E > T * LGT[r() & 65535]) continue;
nx[pa] = v, pv[v] = pa, nx[v] = qa, pv[qa] = v;
nx[pb] = x, pv[x] = pb, nx[x] = qb, pv[qb] = x;
up(a);
if (a != b) up(b);
} else if (a != b) {
int wa = pf[x], wb = v < k ? pf[v] : 0;
if (wa + ld[b] - wb > W || wb + ld[a] - wa > W) continue;
int qa = nx[x], qb = nx[v], ea = pv[k + a], eb = pv[k + b];
d = Dm[cc(x)][cc(qb)] + Dm[cc(v)][cc(qa)] - Dm[cc(x)][cc(qa)] - Dm[cc(v)][cc(qb)];
double E = d - (Sq(wa + ld[b] - wb) - Sq(ld[a]) + Sq(wb + ld[a] - wa) - Sq(ld[b]));
if (E > 0 && E > T * LGT[r() & 65535]) continue;
if (qb != k + b) nx[x] = qb, pv[qb] = x, nx[eb] = k + a, pv[k + a] = eb;
else nx[x] = k + a, pv[k + a] = x;
if (qa != k + a) nx[v] = qa, pv[qa] = v, nx[ea] = k + b, pv[k + b] = ea;
else nx[v] = k + b, pv[k + b] = v;
up(a), up(b);
} else {
if (v >= k) continue;
if (ps[x] > ps[v]) swap(x, v);
while (pv[x] < k && c[pv[x]] == c[x]) x = pv[x];
while (nx[v] < k && c[nx[v]] == c[v]) v = nx[v];
int p = pv[x], q = nx[v];
d = Dm[cc(p)][cc(v)] + Dm[cc(x)][cc(q)] - Dm[cc(p)][cc(x)] - Dm[cc(v)][cc(q)];
if (d > 0 && d > T * LGT[r() & 65535]) continue;
int S[300], l = 0;
for (int g = x;; g = nx[g]) { S[l++] = g; if (g == v) break; }
for (int i = l - 1; i >= 0; i--) nx[p] = S[i], pv[S[i]] = p, p = S[i];
nx[p] = q, pv[q] = p;
up(a);
}
z += d;
if (z < y) y = z, memcpy(bn, nx, sizeof nx);
}
vector<vector<int>> R;
for (int q = 0; q < k; q++)
if (bn[k + q] != k + q) {
R.push_back({});
for (int x = bn[k + q]; x != k + q; x = bn[x]) R.back().push_back(x + 1);
}
if (P("v", 0)) fprintf(stderr, "sa: end=%lld\n", y);
return R;
}
}  // namespace SA
static vector<int> NIG[302];
void buildNIG() {
for (int i = 1; i <= K; i++) {
NIG[i].clear();
for (int x = 1; x <= K; x++) if (x != i) NIG[i].push_back(x);
sort(NIG[i].begin(), NIG[i].end(), [&](int a, int b) { return d[i][a] < d[i][b]; });
}
}
void ruinRecreate(vector<vector<int>> &R, int nRem, int maxStr, vector<char> &dirty) {
vector<int> rt(K + 1, -1), L(R.size(), 0);
dirty.assign(R.size(), 0);
for (int q = 0; q < (int)R.size(); q++) for (int x : R[q]) rt[x] = q, L[q] += dem[x];
int x0 = rng() % K + 1;
vector<int> A, G;
vector<char> rm(K + 1, 0);
auto removeString = [&](int x) {
int q = rt[x];
vector<int> &v = R[q];
int p = find(v.begin(), v.end(), x) - v.begin();
int l = 1 + rng() % max(1, min((int)v.size(), maxStr));
int lo = max(0, p - l + 1), a = lo + rng() % (min(p, (int)v.size() - l) - lo + 1);
for (int i = a; i < a + l; i++) A.push_back(v[i]), rm[v[i]] = 1, L[q] -= dem[v[i]];
v.erase(v.begin() + a, v.begin() + a + l);
G.push_back(q), dirty[q] = 1;
};
removeString(x0);
for (int x : NIG[x0]) {
if ((int)A.size() >= nRem) break;
if (rm[x] || find(G.begin(), G.end(), rt[x]) != G.end()) continue;
removeString(x);
}
int h = rng() % 11;
if (h < 4) shuffle(A.begin(), A.end(), rng);
else if (h < 8) sort(A.begin(), A.end(), [&](int a, int b) { return dem[a] > dem[b]; });
else if (h < 10) sort(A.begin(), A.end(), [&](int a, int b) { return d[0][a] > d[0][b]; });
else sort(A.begin(), A.end(), [&](int a, int b) { return d[0][a] < d[0][b]; });
for (int x : A) {
int bq = -1, bp = 0, bd = 2 * d[0][x];
const int *dx = d[x];
for (int q = 0; q < (int)R.size(); q++) {
if (L[q] + dem[x] > W || R[q].empty()) continue;
vector<int> &v = R[q];
int p = 0, sz = v.size();
for (int i = 0; i <= sz; i++) {
int nc = i < sz ? v[i] : 0, dd = dx[p] + dx[nc] - d[p][nc];
if (dd < bd && (rng() & 127)) bd = dd, bq = q, bp = i;
p = nc;
}
}
if (bq < 0) {
bq = find_if(R.begin(), R.end(), [](vector<int> &v) { return v.empty(); }) - R.begin();
if (bq == (int)R.size()) R.push_back({}), L.push_back(0), dirty.push_back(0);
bp = 0;
}
R[bq].insert(R[bq].begin() + bp, x), L[bq] += dem[x], dirty[bq] = 1;
}
}
void setupItems() {
int G = (int)P("g", 20);
cor.assign(K + 1, {});
{
vector<set<int>> S(K + 1);
for (int i = 1; i <= K; i++) {
vector<pair<int, int>> v;
for (int j = 1; j <= K; j++)
if (j != i) v.push_back({d[i][j], j});
sort(v.begin(), v.end());
for (int t = 0; t < min(G, (int)v.size()); t++) S[i].insert(v[t].second), S[v[t].second].insert(i);
}
for (int i = 1; i <= K; i++) cor[i] = vector<int>(S[i].begin(), S[i].end());
int GC = (int)P("gc", 0), SIB = (int)P("sib", 4), GI = (int)P("gi", 40);
if (GC > 0) {  // client-based neighborhoods
vector<vector<int>> IC(N + 1);
for (int i = 1; i <= K; i++) IC[cl[i]].push_back(i);
for (int i = 1; i <= K; i++) {
vector<pair<int, int>> v;
for (int c = 1; c <= N; c++) if (!IC[c].empty()) v.push_back({Dm[cl[i]][c] + (c == cl[i] ? -1 : 0), c});
sort(v.begin(), v.end());
cor[i].clear();
int nc = 0;
for (auto &pc : v) {
if (nc >= GC || (int)cor[i].size() >= GI) break;
int cnt = 0;
for (int j : IC[pc.second]) if (j != i) { if (pc.second == cl[i] && cnt >= SIB) break; cor[i].push_back(j), cnt++; }
nc++;
}
}
}
base = cor;
}
ord.clear();
for (int i = 1; i <= K; i++) ord.push_back(i), CN[i].cour = i, CN[i].dep = 0;
int md = 0, mw = 0;
for (int i = 0; i <= K; i++)
for (int j = 0; j <= K; j++) md = max(md, d[i][j]);
for (int i = 1; i <= K; i++) mw = max(mw, dem[i]);
PC = max(0.1, min(1000.0, (double)md / mw));
{   // scale penalty by the cost of an extra trip relative to the mean item weight
double sd0 = 0, sw0 = 0;
for (int i = 1; i <= K; i++) sd0 += d[0][i], sw0 += dem[i];
double pc2 = P("pcf", 3.0) * 2 * sd0 / sw0;
PC = max(PC, min(1000.0, pc2));
}
}
int main(int argc, char **argv) {
if (argc > 1) TL = atof(argv[1]);
if (argc > 2) SEED = atoi(argv[2]);
for (int i = 3; i < argc; i++) { string s = argv[i]; auto p = s.find('='); if (p != string::npos) PRM[s.substr(0, p)] = atof(s.c_str() + p + 1); }
rng.seed(SEED);
HL = (int)P("hl", 100);
RUNM = (int)P("runm", 2);
MU = (int)P("mu", 8), LA = (int)P("la", 12);
for (int i = 0; i < 65536; i++) LGT[i] = -log((i + 0.5) / 65536);
SPARE = (int)P("spare", 1000);
scanf("%d%d%d", &N, &K, &W);
for (int i = 0; i <= N; i++)
for (int j = 0; j <= N; j++) scanf("%d", &Dm[i][j]), Xn[i][j] = j, rawD[i][j] = Dm[i][j];
for (int m = 1; m <= N; m++)
for (int i = 0; i <= N; i++)
for (int j = 0; j <= N; j++)
if (Dm[i][m] + Dm[m][j] < Dm[i][j]) Dm[i][j] = Dm[i][m] + Dm[m][j], Xn[i][j] = Xn[i][m];
for (int i = 1; i <= K; i++) scanf("%d%d", &dem[i], &cl[i]);
for (int i = 0; i <= K; i++)
for (int j = 0; j <= K; j++) d[i][j] = Dm[cl[i]][cl[j]];
if (exactSolve()) return 0;
int K0 = K;
static int dem0[302], cl0[302];
vector<vector<int>> members;
bool AGG = false;
{
long long sw0 = 0;
for (int i = 1; i <= K; i++) sw0 += dem[i];
int LB0 = (int)((sw0 + W - 1) / W);
double fill = (double)sw0 / ((double)LB0 * W), ap = P("agg", -1);
int nUsed = 0;
{
vector<char> used(N + 1, 0);
for (int i = 1; i <= K; i++) if (!used[cl[i]]) used[cl[i]] = 1, nUsed++;
}
double clientLoad = (double)sw0 / max(1, nUsed) / W;  // mean client total relative to the truck: small => splitting clients is rarely useful
AGG = ap < 0 ? (K >= (int)P("aggk", 60) && LB0 <= (int)P("aggtr", 5) && fill <= P("aggfill", 1.0) && clientLoad <= P("aggload", 0.05) && sw0 > W) : ap > 0;
if (AGG) {
for (int i = 1; i <= K; i++) dem0[i] = dem[i], cl0[i] = cl[i];
vector<vector<int>> byc(N + 1);
for (int i = 1; i <= K; i++) byc[cl[i]].push_back(i);
members.assign(1, {});
int kp = 0;
for (int c = 1; c <= N; c++) {
if (byc[c].empty()) continue;
vector<int> its = byc[c];
sort(its.begin(), its.end(), [&](int a, int b) { return dem0[a] > dem0[b]; });
vector<int> load;
vector<vector<int>> ch;
for (int x : its) {
int q = 0;
while (q < (int)ch.size() && load[q] + dem0[x] > W) q++;
if (q == (int)ch.size()) ch.push_back({}), load.push_back(0);
ch[q].push_back(x), load[q] += dem0[x];
}
for (int q = 0; q < (int)ch.size(); q++) kp++, dem[kp] = load[q], cl[kp] = c, members.push_back(ch[q]);
}
if (kp == K0) {  // one item per client already: nothing to aggregate
for (int i = 1; i <= K; i++) dem[i] = dem0[i], cl[i] = cl0[i];
AGG = false;
} else {
K = kp;
for (int i = 0; i <= K; i++) for (int j = 0; j <= K; j++) d[i][j] = Dm[cl[i]][cl[j]];
}
}
if (P("v", 0)) fprintf(stderr, "agg=%d K0=%d K'=%d LB=%d fill=%.3f clientLoad=%.3f\n", (int)AGG, K0, K, LB0, fill, clientLoad);
}
RoutePool::enabled = AGG && K <= 128 && P("pool", 1);
POLAR = (int)P("pol", 0);
if (POLAR) computeMDS();
setupItems();
long long it = 0;
{   // feasible seed solutions: next-fit along a nearest-neighbour client order, and FFD by weight
vector<int> ordC, used(N + 1, 0);
for (int p = 0, t = 0; t < N; t++) {
int b = -1;
for (int j = 1; j <= N; j++) if (!used[j] && (b < 0 || Dm[p][j] < Dm[p][b])) b = j;
used[b] = 1, ordC.push_back(b), p = b;
}
vector<int> pos(N + 1);
for (int i = 0; i < N; i++) pos[ordC[i]] = i;
vector<int> items(K);
iota(items.begin(), items.end(), 1);
for (int variant = 0; variant < 2 && now() < TL; variant++) {
Ind I;
if (variant == 0) {
sort(items.begin(), items.end(), [&](int a, int b) { return pos[cl[a]] < pos[cl[b]]; });
I.T = items;
split(I);
} else {
sort(items.begin(), items.end(), [&](int a, int b) { return pos[cl[a]] < pos[cl[b]]; });
stable_sort(items.begin(), items.end(), [&](int a, int b) { return dem[a] > dem[b]; });
vector<int> load;
for (int x : items) {
int q = 0;
while (q < (int)I.R.size() && load[q] + dem[x] > W) q++;
if (q == (int)I.R.size()) I.R.push_back({}), load.push_back(0);
I.R[q].push_back(x), load[q] += dem[x];
}
for (auto &r : I.R) sort(r.begin(), r.end(), [&](int a, int b) { return pos[cl[a]] < pos[cl[b]]; });
I.T.clear();
for (auto &r : I.R) for (int x : r) I.T.push_back(x);
I.eval();
}
if (P("v", 0)) fprintf(stderr, "seed%d: dis=%.0f exc=%.0f feas=%d routes=%d\n", variant, I.dis, I.exc, (int)I.feas, (int)I.R.size());
LS(I, PC);
if (P("v", 0)) fprintf(stderr, "  after LS: dis=%.0f exc=%.0f feas=%d\n", I.dis, I.exc, (int)I.feas);
if (!I.feas) LS(I, PC * 10);
if (!I.feas) LS(I, PC * 100);
if (P("v", 0)) fprintf(stderr, "  after repair: dis=%.0f exc=%.0f feas=%d PC=%.2f\n", I.dis, I.exc, (int)I.feas, PC);
add(I, 0);
}
}
for (int i = 0; i < 30 && now() < TL; i++) {
Ind I;
I.T.resize(K);
iota(I.T.begin(), I.T.end(), 1);
shuffle(I.T.begin(), I.T.end(), rng);
split(I), LS(I, PC), add(I, 1);
if (!I.feas && rng() % 2) {
LS(I, PC * 10);
if (I.feas) add(I, 0);
}
}
int NIR = (int)P("nir", 0), noimp = 0, restarts = 0, PEN = (int)P("pen", 20);
double SF = P("sf", 0.4), SAF = P("saf", 0), THGS = TL * (1 - SF - SAF);
if (AGG) { SF = P("sf2", 0.1), SAF = 0, THGS = TL * P("aggt", 0.5); }
if (AGG && PRM.find("nir") == PRM.end()) NIR = 300;  // restarts on stagnation help the aggregated search escape its attractor
double sumw = 0;
for (int i = 1; i <= K; i++) sumw += dem[i];
double ipt = (double)K / ceil(sumw / W);
bool saFirst = P("mode", 0) == 1 || (P("mode", 0) == 0 && ipt <= P("ipt", 3.5));
if (RUNM == 2) RUNM = ipt >= P("rmipt", 12) ? 1 : 0;
if (P("pl", -1) < 0) PRM["pl"] = ipt >= P("rmipt", 12) ? 1 : 0;
if (P("v", 0)) fprintf(stderr, "ipt=%.2f saFirst=%d runm=%d pl=%.0f\n", ipt, (int)saFirst, RUNM, P("pl", -1));
if (sumw <= W && P("ils", 1)) THGS = TL * P("ilsh", 0.4), saFirst = false;
if (saFirst) {  // SA from the seed solution with high temperature takes (almost) all the time
SF = P("sfsa", 0), SAF = 0, THGS = TL * (1 - SF);
vector<vector<int>> R1 = SA::run(best->R, THGS, P("sa0h", 20), P("sa1h", 0.5));
Ind I;
I.R = R1;
for (auto &r : I.R) for (int x : r) I.T.push_back(x);
I.eval();
add(I, 0);
}
if (P("mode", 0) == 3) {  // ILS
buildNIG();
int ILR = (int)P("ilr", 20), ILS_MAXSTR = (int)P("ilms", 6), ILLOC = (int)P("illoc", 1);
double IT0 = P("ilt0", 5), IT1 = P("ilt1", 0.3), tStart = now();
vector<vector<int>> cur = best->R;
double curCost = best->dis;
long long ilsAcc = 0, ilsBest = 0;
while (now() < THGS) {
it++;
double e = now(), T = IT0 * pow(IT1 / IT0, (e - tStart) / max(1e-9, THGS - tStart));
Ind C;
C.R = cur;
vector<char> dirty;
ruinRecreate(C.R, ILR, ILS_MAXSTR, dirty);
for (auto &r : C.R) for (int x : r) C.T.push_back(x);
C.eval();
LS(C, PC, ILLOC ? &dirty : nullptr);
if (!C.feas) { LS(C, PC * 10); if (!C.feas) LS(C, PC * 100); }
if (!C.feas) continue;
if (C.dis < best->dis - EPS) ilsBest++;
add(C, 0);
if (C.dis < curCost + T * LGT[rng() & 65535]) cur = C.R, curCost = C.dis, ilsAcc++;
if (it % 50 == 0) refresh();
}
if (P("v", 0)) fprintf(stderr, "ils: iters=%lld acc=%lld best_upd=%lld best=%.0f\n", it, ilsAcc, ilsBest, best->dis);
}
double AMIN = P("amin", 0.05), AF = P("af", 1.0);
bool AUTO = P("auto", 1) > 0;
auto hgsLoop = [&](double tEnd) {
double seen = best ? best->dis : 1e18, lastImp = now();
while (now() < tEnd) {
if (best && best->dis < seen - EPS) seen = best->dis, lastImp = now();
if (AUTO && (it & 7) == 0 && now() - lastImp > max(AMIN, AF * lastImp)) break;
it++;
Ind C;
Ind *a = tour(), *b = tour();
ox(C, a, b);
LS(C, PC);
bool imp = add(C, 1);
if (!C.feas && (PF.empty() || rng() % 2)) {
LS(C, PC * 10);
if (!C.feas && PF.empty()) LS(C, PC * 100);
if (C.feas) imp |= add(C, 0);
}
if (imp) noimp = 0; else noimp++;
if (it % PEN == 0) penal();
if (it % 50 == 0) refresh();
if (NIR > 0 && noimp >= NIR) {  // restart: wipe population, keep best
noimp = 0, restarts++;
for (Ind *x : PF) delete x;
for (Ind *x : PI) delete x;
PF.clear(), PI.clear(), hist.clear();
cor = base;
for (int i = 0; i < 30 && now() < tEnd; i++) {
Ind I;
I.T.resize(K);
iota(I.T.begin(), I.T.end(), 1);
shuffle(I.T.begin(), I.T.end(), rng);
split(I), LS(I, PC), add(I, 1);
if (!I.feas && rng() % 2) {
LS(I, PC * 10);
if (I.feas) add(I, 0);
}
}
}
}
};
double poolTime = RoutePool::enabled ? TL * P("pooltime", 0.05) : 0;
if (P("mode", 0) != 3) hgsLoop(THGS - poolTime);
if (AUTO && P("mode", 0) != 3 && !saFirst) {
double r = now() / max(1e-9, THGS - poolTime);
if (r < 1) TL *= r, THGS *= r, poolTime *= r;
if (P("v", 0)) fprintf(stderr, "auto: genetic phase stopped at %.3f s, new total budget %.3f s\n", now(), TL);
}
if (RoutePool::enabled && best) {
Ind combined;
combined.R = RoutePool::recombine(*best, THGS);
for (auto &r : combined.R) for (int x : r) combined.T.push_back(x);
combined.eval();
add(combined, false);
}
RoutePool::enabled = false;
if (P("v", 0)) fprintf(stderr, "gens=%lld restarts=%d best=%.0f\n", it, restarts, best ? best->pc : -1);
if (!best) {
best = new Ind;
for (int i = 1; i <= K; i++) best->R.push_back({i});
}
if (AGG) {  // phase 2: expand the aggregated elite into item-level individuals and continue HGS on items
auto expand = [&](vector<vector<int>> &R) {
vector<vector<int>> ex;
for (auto &r : R) {
vector<int> v;
for (int p : r) for (int x : members[p]) v.push_back(x);
if (!v.empty()) ex.push_back(v);
}
return ex;
};
vector<vector<vector<int>>> elite;
elite.push_back(expand(best->R));
int SEEDN = (int)P("seedn", 6);
for (Ind *x : PF) if ((int)elite.size() < SEEDN) elite.push_back(expand(x->R));
double aggBest = best->dis;
K = K0;
for (int i = 1; i <= K; i++) dem[i] = dem0[i], cl[i] = cl0[i];
for (int i = 0; i <= K; i++) for (int j = 0; j <= K; j++) d[i][j] = Dm[cl[i]][cl[j]];
setupItems();
for (Ind *x : PF) delete x;
for (Ind *x : PI) delete x;
PF.clear(), PI.clear(), hist.clear();
delete best;
best = nullptr;
for (auto &R : elite) {
Ind I;
I.R = R;
for (auto &r : I.R) for (int x : r) I.T.push_back(x);
I.eval();
LS(I, PC);
if (!I.feas) LS(I, PC * 10);
if (!I.feas) LS(I, PC * 100);
add(I, 0);
}
double T2 = TL * (1 - SF);
for (int i = 0; i < (int)P("rand2", 20) && now() < T2; i++) {
Ind I;
I.T.resize(K);
iota(I.T.begin(), I.T.end(), 1);
shuffle(I.T.begin(), I.T.end(), rng);
split(I), LS(I, PC), add(I, 1);
if (!I.feas && rng() % 2) {
LS(I, PC * 10);
if (I.feas) add(I, 0);
}
}
long long it1 = it;
hgsLoop(T2);
if (AUTO) {
double r = now() / max(1e-9, T2);
if (r < 1) TL *= r;
if (P("v", 0)) fprintf(stderr, "auto: item phase stopped at %.3f s, new total budget %.3f s\n", now(), TL);
}
if (P("v", 0)) fprintf(stderr, "agg phase2: items K=%d, agg best=%.0f -> item best=%.0f, gens2=%lld, t=%.2f\n", K, aggBest, best ? best->dis : -1, it - it1, now());
}
vector<vector<int>> fin = best->R;
if (sumw <= W && P("ils", 1)) {  // one trip is enough: pure TSP, polish with ILS
vector<int> rep, all;  // one representative item per client; siblings are glued after the ILS
vector<vector<int>> byc(N + 1);
for (auto &r : fin) for (int x : r) { if (byc[cl[x]].empty()) rep.push_back(x); byc[cl[x]].push_back(x); }
rep = tspILS(rep, TL);
for (int x : rep) for (int y : byc[cl[x]]) all.push_back(y);
fin = {all};
} else {
if (SAF > 0) fin = SA::run(fin, THGS + TL * SAF, P("sa0", 5), P("sa1", 0.3));
if (SF > 0) fin = sisr(fin, TL, P("t0", 7), P("t1", 0.2));
}
printSol(fin, -1);
}
