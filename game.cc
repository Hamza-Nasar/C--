// #include <iostream>
// #include <conio.h>   // for _kbhit() and _getch()
// #include <windows.h> // for Sleep()
// using namespace std;

// bool gameOver;
// const int width = 20;
// const int height = 20;
// int x, y, fruitX, fruitY, score;
// int tailX[100], tailY[100];
// int nTail;
// enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
// eDirection dir;

// void Setup() {
//     gameOver = false;
//     dir = STOP;
//     x = width / 2;
//     y = height / 2;
//     fruitX = rand() % width;
//     fruitY = rand() % height;
//     score = 0;
// }

// void Draw() {
//     system("cls"); // clear screen
//     for (int i = 0; i < width + 2; i++)
//         cout << "#";
//     cout << endl;

//     for (int i = 0; i < height; i++) {
//         for (int j = 0; j < width; j++) {
//             if (j == 0)
//                 cout << "#"; // wall

//             if (i == y && j == x)
//                 cout << "O"; // snake head
//             else if (i == fruitY && j == fruitX)
//                 cout << "F"; // fruit
//             else {
//                 bool print = false;
//                 for (int k = 0; k < nTail; k++) {
//                     if (tailX[k] == j && tailY[k] == i) {
//                         cout << "o";
//                         print = true;
//                     }
//                 }
//                 if (!print)
//                     cout << " ";
//             }

//             if (j == width - 1)
//                 cout << "#"; // wall
//         }
//         cout << endl;
//     }

//     for (int i = 0; i < width + 2; i++)
//         cout << "#";
//     cout << endl;

//     cout << "Score: " << score << endl;
// }

// void Input() {
//     if (_kbhit()) {
//         switch (_getch()) {
//         case 'a':
//             dir = LEFT;
//             break;
//         case 'd':
//             dir = RIGHT;
//             break;
//         case 'w':
//             dir = UP;
//             break;
//         case 's':
//             dir = DOWN;
//             break;
//         case 'x':
//             gameOver = true;
//             break;
//         }
//     }
// }

// void Logic() {
//     int prevX = tailX[0];
//     int prevY = tailY[0];
//     int prev2X, prev2Y;
//     tailX[0] = x;
//     tailY[0] = y;
//     for (int i = 1; i < nTail; i++) {
//         prev2X = tailX[i];
//         prev2Y = tailY[i];
//         tailX[i] = prevX;
//         tailY[i] = prevY;
//         prevX = prev2X;
//         prevY = prev2Y;
//     }

//     switch (dir) {
//     case LEFT:
//         x--;
//         break;
//     case RIGHT:
//         x++;
//         break;
//     case UP:
//         y--;
//         break;
//     case DOWN:
//         y++;
//         break;
//     default:
//         break;
//     }

//     // If snake hits wall → game over
//     if (x >= width || x < 0 || y >= height || y < 0)
//         gameOver = true;

//     // If snake hits itself → game over
//     for (int i = 0; i < nTail; i++)
//         if (tailX[i] == x && tailY[i] == y)
//             gameOver = true;

//     // If fruit eaten → increase score & tail
//     if (x == fruitX && y == fruitY) {
//         score += 10;
//         fruitX = rand() % width;
//         fruitY = rand() % height;
//         nTail++;
//     }
// }

// int main() {
//     Setup();
//     while (!gameOver) {
//         Draw();
//         Input();
//         Logic();
//         Sleep(100); // speed control
//     }
//     cout << "Game Over! Final Score: " << score << endl;
//     return 0;
// }







#include <bits/stdc++.h>
using namespace std;

struct Vec { int r, c; };

struct Player {
    Vec pos{};
    int hp = 100;
    int ammo = 6;
    int medkits = 0;
    bool alive = true;
};

struct Bot {
    Vec pos{};
    bool alive = true;
};

static const int H = 20, W = 20;
static const char EMPTY='.', WALL='#', PLAYER='@', BOT='B', LOOT='+';
static mt19937 rng((uint32_t)chrono::high_resolution_clock::now().time_since_epoch().count());

struct Game {
    vector<string> g;
    Player me;
    vector<Bot> bots;
    set<pair<int,int>> loot;
    int turn = 0;
    int ringMinR=0, ringMinC=0, ringMaxR=H-1, ringMaxC=W-1;

    Game(int botCount=6, int wallCount=35, int lootCount=20) {
        g.assign(H, string(W, EMPTY));
        // Random walls
        uniform_int_distribution<int> R(0,H-1), C(0,W-1);
        for (int i=0;i<wallCount;i++){
            int r=R(rng), c=C(rng);
            if ((r==0||c==0||r==H-1||c==W-1)) continue;
            g[r][c]=WALL;
        }
        // Place player
        me.pos = randEmpty();
        g[me.pos.r][me.pos.c] = PLAYER;

        // Place bots
        for(int i=0;i<botCount;i++){
            Bot b; b.pos = randEmpty(); bots.push_back(b);
            g[b.pos.r][b.pos.c] = BOT;
        }
        // Place loot
        for(int i=0;i<lootCount;i++){
            Vec v = randEmpty();
            loot.insert({v.r,v.c});
        }
    }

    Vec randEmpty() {
        uniform_int_distribution<int> R(0,H-1), C(0,W-1);
        while (true){
            int r=R(rng), c=C(rng);
            if (g[r][c]==EMPTY) return {r,c};
        }
    }

    bool inBounds(int r,int c){ return r>=0&&c>=0&&r<H&&c<W; }
    bool inRing(int r,int c){
        return r>=ringMinR && r<=ringMaxR && c>=ringMinC && c<=ringMaxC;
    }

    void draw() {
        system(
#ifdef _WIN32
        "cls"
#else
        "clear"
#endif
        );
        // draw grid with ring border
        for(int r=0;r<H;r++){
            for(int c=0;c<W;c++){
                char ch = g[r][c];
                if (ch==EMPTY && loot.count({r,c})) ch = LOOT;
                // ring visual: out-of-ring tiles show as dark dots
                if (!inRing(r,c) && ch==EMPTY) ch = ' ';
                cout<<ch;
            }
            cout<<"\n";
        }
        cout<<"Turn: "<<turn
            <<" | HP: "<<me.hp
            <<" | Ammo: "<<me.ammo
            <<" | Medkits: "<<me.medkits
            <<" | Bots alive: "<<count_if(bots.begin(),bots.end(),[](auto& b){return b.alive;})
            <<"\n";
        cout<<"Controls: WASD move | F then WASD to shoot | E pick | Q quit\n";
        cout<<"Tip: Stay inside the safe zone (visible area). Outside hurts each turn!\n";
    }

    bool isBlocked(int r,int c){
        if(!inBounds(r,c)) return true;
        if(g[r][c]==WALL) return true;
        return false;
    }

    pair<bool, Vec> firstEntityInSight(Vec from, Vec dir, function<bool(char)> isTarget) {
        int r=from.r+dir.r, c=from.c+dir.c;
        while(inBounds(r,c)){
            char ch = g[r][c];
            if (ch==WALL) return {false, {-1,-1}};
            if (isTarget(ch)) return {true, {r,c}};
            r+=dir.r; c+=dir.c;
        }
        return {false, {-1,-1}};
    }

    void applyRingDamage() {
        // Each entity outside ring takes 10 damage per turn
        if (!inRing(me.pos.r, me.pos.c)) {
            me.hp -= 10;
            if (me.hp<=0){ me.alive=false; g[me.pos.r][me.pos.c]=EMPTY; }
        }
        for (auto &b: bots){
            if (!b.alive) continue;
            if (!inRing(b.pos.r, b.pos.c)) {
                // bots also hurt by ring
                // they have ~50 HP implicitly; two ticks kill
                // keep it simple: 20 per tick
                bool dead = (uniform_int_distribution<int>(0,1)(rng)==1); // 50% chance die when outside to keep tension
                if (dead) { b.alive=false; if(g[b.pos.r][b.pos.c]==BOT) g[b.pos.r][b.pos.c]=EMPTY; }
            }
        }
    }

    void shrinkRing(){
        if (turn%3==0 && ringMinR<ringMaxR && ringMinC<ringMaxC){
            ringMinR++; ringMinC++; ringMaxR--; ringMaxC--;
        }
    }

    void pickup(){
        auto it = loot.find({me.pos.r, me.pos.c});
        if (it!=loot.end()){
            // 50/50 ammo or medkit
            if (uniform_int_distribution<int>(0,1)(rng)==0){
                me.ammo += 2;
                msg("Picked up ammo (+2).");
            } else {
                me.medkits += 1;
                msg("Picked up medkit (+1).");
            }
            loot.erase(it);
        } else {
            msg("Nothing to pick up here.");
        }
    }

    void heal(){
        if(me.medkits>0 && me.hp<100){
            me.medkits--; me.hp = min(100, me.hp+35);
            msg("Used medkit (+35 HP).");
        }
    }

    void shoot(Vec dir){
        if(me.ammo<=0){ msg("No ammo!"); return; }
        me.ammo--;
        auto res = firstEntityInSight(me.pos, dir, [&](char ch){ return ch==BOT; });
        if (res.first){
            // find bot at res.second and kill it
            for (auto &b: bots){
                if (b.alive && b.pos.r==res.second.r && b.pos.c==res.second.c){
                    b.alive=false;
                    g[b.pos.r][b.pos.c]=EMPTY;
                    msg("Hit! Bot eliminated.");
                    return;
                }
            }
        } else {
            msg("Miss…");
        }
    }

    void botsAct(){
        for (auto &b: bots){
            if(!b.alive) continue;
            // If in same row/col and no wall, 20% chance they shoot
            Vec dir{0,0};
            if (b.pos.r==me.pos.r){
                dir = {0, me.pos.c>b.pos.c?1:-1};
                if(clearLOS(b.pos,dir)) {
                    if (uniform_int_distribution<int>(1,100)(rng)<=20) {
                        // bot shot: 30 dmg
                        me.hp -= 30;
                        msg("A bot shot you! (-30 HP)");
                        if (me.hp<=0){ me.alive=false; g[me.pos.r][me.pos.c]=EMPTY; }
                        continue;
                    }
                }
            } else if (b.pos.c==me.pos.c){
                dir = {me.pos.r>b.pos.r?1:-1, 0};
                if(clearLOS(b.pos,dir)) {
                    if (uniform_int_distribution<int>(1,100)(rng)<=20) {
                        me.hp -= 30;
                        msg("A bot shot you! (-30 HP)");
                        if (me.hp<=0){ me.alive=false; g[me.pos.r][me.pos.c]=EMPTY; }
                        continue;
                    }
                }
            }
            // Otherwise move 1 step toward player (avoid walls/bounds)
            Vec step = bestStepToward(b.pos, me.pos);
            int nr=b.pos.r+step.r, nc=b.pos.c+step.c;
            if (inBounds(nr,nc) && g[nr][nc]!=WALL && !(nr==me.pos.r && nc==me.pos.c)){
                if (g[b.pos.r][b.pos.c]==BOT) g[b.pos.r][b.pos.c]=EMPTY;
                b.pos.r=nr; b.pos.c=nc;
                if (g[nr][nc]==EMPTY) g[nr][nc]=BOT;
            }
            // If adjacent to player, melee
            if (abs(b.pos.r-me.pos.r)+abs(b.pos.c-me.pos.c)==1 && me.alive){
                me.hp -= 20;
                msg("Bot punched you! (-20 HP)");
                if (me.hp<=0){ me.alive=false; g[me.pos.r][me.pos.c]=EMPTY; }
            }
        }
    }

    bool clearLOS(Vec from, Vec dir){
        int r=from.r+dir.r, c=from.c+dir.c;
        while (inBounds(r,c)){
            if (g[r][c]==WALL) return false;
            if (r==me.pos.r && c==me.pos.c) return true;
            r+=dir.r; c+=dir.c;
        }
        return false;
    }

    Vec bestStepToward(Vec a, Vec b){
        // simple greedy
        int dr = (b.r==a.r?0:(b.r>a.r?1:-1));
        int dc = (b.c==a.c?0:(b.c>a.c?1:-1));
        // try straight choices in random order
        vector<Vec> choices;
        choices.push_back({dr,0});
        choices.push_back({0,dc});
        choices.push_back({dr,dc}); // diagonal attempt but we’ll clamp to 4-dir
        shuffle(choices.begin(), choices.end(), rng);
        for (auto v: choices){
            Vec u = v;
            if (abs(u.r)+abs(u.c)>1){ // clamp to 4-dir
                if (uniform_int_distribution<int>(0,1)(rng)==0) u.c=0; else u.r=0;
            }
            int nr=a.r+u.r, nc=a.c+u.c;
            if (inBounds(nr,nc) && g[nr][nc]!=WALL) return u;
        }
        return {0,0};
    }

    void msg(const string& s){ cout<<s<<"\n"; }

    bool everyoneElseDead() const {
        for (auto &b: bots) if (b.alive) return false;
        return true;
    }

    void handleInputTurn() {
        cout<<"Action: ";
        string line; getline(cin, line);
        if (line.empty()) { /* skip */ return; }
        char a = tolower(line[0]);
        if (a=='q'){ me.alive=false; return; }

        // Heal if user types 'h'
        if (a=='h'){ heal(); return; }

        // Shoot: "f w", "f a", etc.
        if (a=='f'){
            if (line.size()<3){ msg("Use: f <w|a|s|d>"); return; }
            char dir = tolower(line[2]);
            if (dir=='w') shoot({-1,0});
            else if (dir=='s') shoot({1,0});
            else if (dir=='a') shoot({0,-1});
            else if (dir=='d') shoot({0,1});
            else msg("Unknown direction.");
            return;
        }

        // Pick up
        if (a=='e'){ pickup(); return; }

        // Move
        int nr = me.pos.r, nc = me.pos.c;
        if (a=='w') nr--;
        else if (a=='s') nr++;
        else if (a=='a') nc--;
        else if (a=='d') nc++;
        else { msg("Unknown command."); return; }

        if (!inBounds(nr,nc) || g[nr][nc]==WALL){
            msg("Blocked.");
            return;
        }
        // Move into tile; if bot there, melee
        if (g[nr][nc]==BOT){
            // trade hits; stronger if you initiate
            msg("You engaged a bot in melee!");
            // 50 damage to bot, 15 to you
            auto it = find_if(bots.begin(), bots.end(), [&](auto& b){return b.alive && b.pos.r==nr && b.pos.c==nc;});
            if (it!=bots.end()){ it->alive=false; }
            me.hp -= 15;
            if (me.hp<=0){ me.alive=false; }
            g[nr][nc]=EMPTY;
        } else {
            g[me.pos.r][me.pos.c]=EMPTY;
            me.pos.r=nr; me.pos.c=nc;
            g[nr][nc]=PLAYER;
        }
    }

    void loop(){
        while (me.alive){
            draw();
            if (everyoneElseDead()){
                cout<<"🥳 You win! All bots eliminated in "<<turn<<" turns.\n";
                break;
            }
            handleInputTurn();
            if (!me.alive) break;
            botsAct();
            applyRingDamage();
            shrinkRing();
            turn++;
            if (me.hp<=0){ me.alive=false; }
        }
        if (!me.alive){
            cout<<"💀 Game Over. Turns survived: "<<turn<<"\n";
        }
        cout<<"Thanks for playing!\n";
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout<<"Mini Battle Royale (ASCII) — Free Fire–inspired\n";
    cout<<"Eliminate bots and survive as the ring shrinks.\n";
    cout<<"Press ENTER to start...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    Game game(/*bots*/7, /*walls*/40, /*loot*/22);
    game.loop();
    return 0;
}





//For code run

g++ -std=c++17 mini_battle_royale.cpp -o royale
royale
