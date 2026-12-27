#include <bits/stdc++.h>
using namespace std;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout << fixed << setprecision(14);
    int K;
    if (!(cin >> K)) return 0;
    const int MAX_P = 1000;
    vector<double> log_fact(MAX_P + 1, 0.0);
    for (int i = 1; i <= MAX_P; ++i) {
        log_fact[i] = log_fact[i-1] + log(i);
    }
    auto log_binom = [&](int n, int k) -> double {
        if (k < 0 || k > n) return -1e18;
        return log_fact[n] - log_fact[k] - log_fact[n-k];
    };
    while(K--){
        int P, x1, y1, z1, x2, y2, z2;
        cin >> P >> x1 >> y1 >> z1 >> x2 >> y2 >> z2;
        int dx = x2 - x1;
        int dy = y2 - y1;
        int dz = z2 - z1;
        int sx = abs(dx);
        int sy = abs(dy);
        int sz = abs(dz);
        int manhattan = sx + sy + sz;
        if(manhattan > P || (P - manhattan) % 2 != 0){
            cout << 0.0 << "\n";
            continue;
        }
        int extra = P - manhattan;
        int u = extra / 2;
        double log_sum = -1e300;
        for(int i=0; i<=u; i++){
            for(int j=0; j<=u-i; j++){
                int k = u - i - j;
                int Nx = sx + 2*i;
                int Ny = sy + 2*j;
                int Nz = sz + 2*k;
                if(Nx + Ny + Nz != P) continue;
                if((Nx + dx) % 2 != 0) continue;
                if((Ny + dy) % 2 != 0) continue;
                if((Nz + dz) % 2 != 0) continue;
                int fx = (Nx + dx) / 2;
                int fy = (Ny + dy) / 2;
                int fz = (Nz + dz) / 2;
                if(fx < 0 || fx > Nx) continue;
                if(fy < 0 || fy > Ny) continue;
                if(fz < 0 || fz > Nz) continue;
                double log_ways = log_fact[P]
                                 - log_fact[Nx] - log_fact[Ny] - log_fact[Nz]
                                 + log_binom(Nx, fx)
                                 + log_binom(Ny, fy)
                                 + log_binom(Nz, fz);
                log_sum = max(log_sum, log_ways);
            }
        }
        if (log_sum < -1000) {
            cout << 0.0 << "\n";
            continue;
        }
        double sum = 0.0;
        for(int i=0; i<=u; i++){
            for(int j=0; j<=u-i; j++){
                int k = u - i - j;
                int Nx = sx + 2*i;
                int Ny = sy + 2*j;
                int Nz = sz + 2*k;
                if(Nx + Ny + Nz != P) continue;
                if((Nx + dx) % 2 != 0) continue;
                if((Ny + dy) % 2 != 0) continue;
                if((Nz + dz) % 2 != 0) continue;
                int fx = (Nx + dx) / 2;
                int fy = (Ny + dy) / 2;
                int fz = (Nz + dz) / 2;
                if(fx < 0 || fx > Nx) continue;
                if(fy < 0 || fy > Ny) continue;
                if(fz < 0 || fz > Nz) continue;
                double log_ways = log_fact[P]
                                 - log_fact[Nx] - log_fact[Ny] - log_fact[Nz]
                                 + log_binom(Nx, fx)
                                 + log_binom(Ny, fy)
                                 + log_binom(Nz, fz);
                sum += exp(log_ways - log_sum);
            }
        }
        double log_prob = log_sum + log(sum) - P * log(6.0);
        if (log_prob < -1000) {
            cout << 0.0 << "\n";
        } else {
            double prob = exp(log_prob);
            cout << prob << "\n";
        }
    }
    return 0;
}
