#include <bits/stdc++.h>
using namespace std;

struct StateKeyHash {
    size_t operator()(const array<int,4>& a) const noexcept {
        // Combine r, c, dir, epoch into a hash
        // a[0]=r, a[1]=c, a[2]=dir, a[3]=epoch
        uint64_t key = ((uint64_t)a[3] << 16) | ((a[0]*10 + a[1])<<2) | (a[2] & 3);
        // simple hashing
        key ^= (key >> 33);
        key *= 0xff51afd7ed558ccdULL;
        key ^= (key >> 33);
        key *= 0xc4ceb9fe1a85ec53ULL;
        key ^= (key >> 33);
        return static_cast<size_t>(key);
    }
};

struct StateKeyEq {
    bool operator()(const array<int,4>& a, const array<int,4>& b) const noexcept {
        return a[0]==b[0] && a[1]==b[1] && a[2]==b[2] && a[3]==b[3];
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int H = 10, W = 10;
    vector<vector<int>> g(H, vector<int>(W));
    int sr = -1, sc = -1;
    for(int i=0;i<H;i++){
        for(int j=0;j<W;j++){
            if(!(cin>>g[i][j])) return 0;
            if(g[i][j]==4){ sr=i; sc=j; }
        }
    }
    if(sr==-1){
        return 0;
    }

    // Directions: 0=up,1=right,2=down,3=left
    const int dr[4] = {-1,0,1,0};
    const int dc[4] = {0,1,0,-1};

    int dir = 0; // initial facing up
    long long score = 0;
    int epoch = 0; // increases when a pellet is eaten

    // treat starting cell as empty for movement
    // We do not count score at start

    unordered_set<array<int,4>, StateKeyHash, StateKeyEq> seen;

    int r = sr, c = sc;
    while(true){
        array<int,4> key{r,c,dir,epoch};
        if(seen.find(key)!=seen.end()){
            cout << "Silly Pacman" << '\n';
            return 0;
        }
        seen.insert(key);

        // choose next direction by right-hand rule: right > straight > left > back
        int candidates[4] = {(dir+1)&3, dir, (dir+3)&3, (dir+2)&3};
        int chosen = -1;
        for(int k=0;k<4;k++){
            int nd = candidates[k];
            int nr = r + dr[nd];
            int nc = c + dc[nd];
            if(nr<0 || nr>=H || nc<0 || nc>=W) continue; // out of bounds treated as wall
            if(g[nr][nc]==0) continue; // wall
            chosen = nd;
            break;
        }
        if(chosen==-1){
            // No valid move; treat as stuck -> loop of length 0 -> Silly Pacman
            cout << "Silly Pacman" << '\n';
            return 0;
        }
        dir = chosen;
        r += dr[dir];
        c += dc[dir];

        // Now process the cell we moved into
        if(g[r][c]==3){
            score -= 500;
            cout << score << '\n';
            return 0;
        }
        if(g[r][c]==2){
            score += 2;
            g[r][c] = 1; // pellet consumed
            ++epoch; // environment changed
        }
        // if 1 or 4, nothing else happens; 4 should only be start but in case revisit, treat as empty
    }
}
