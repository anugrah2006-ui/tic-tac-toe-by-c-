#include <bits/stdc++.h>
using namespace std;

// Simple, modern C++17 console Tic-Tac-Toe
// Modes: Human vs Human, Human vs AI (unbeatable via minimax)
// Compile:  g++ -std=gnu++17 -O2 -pipe -static -s -o ttt ttt.cpp
// Run:      ./ttt

struct Game {
    array<char,9> b{}; // board cells: indices 0..8
    char human = 'X';
    char ai    = 'O';

    void reset() { b.fill(' '); }

    static void drawBoard(const array<char,9>& r){
        auto cell=[&](int i){ return r[i]==' ' ? char('1'+i) : r[i]; };
        cout << "\n";
        cout << "  " << cell(0) << " | " << cell(1) << " | " << cell(2) << "\n";
        cout << " ---+---+---\n";
        cout << "  " << cell(3) << " | " << cell(4) << " | " << cell(5) << "\n";
        cout << " ---+---+---\n";
        cout << "  " << cell(6) << " | " << cell(7) << " | " << cell(8) << "\n\n";
    }

    static int winner(const array<char,9>& r){
        static const int lines[8][3]={{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
        for(auto &ln:lines){
            char a=r[ln[0]], c=r[ln[1]], d=r[ln[2]];
            if(a!=' ' && a==c && c==d) return a=='X'? 1 : -1; // X win => 1, O win => -1
        }
        // 0 for no winner yet, 2 for draw
        for(char ch: r) if(ch==' ') return 0;
        return 2;
    }

    static bool isFull(const array<char,9>& r){ return all_of(r.begin(), r.end(), [](char c){return c!=' ';}); }

    static vector<int> emptyCells(const array<char,9>& r){
        vector<int> v; v.reserve(9);
        for(int i=0;i<9;++i) if(r[i]==' ') v.push_back(i);
        return v;
    }

    // Minimax with depth for better move ordering and faster wins
    int minimax(array<char,9>& r, bool turnX, int depth, int alpha, int beta){
        int w = winner(r);
        if(w==1)  return 10 - depth;   // X wins
        if(w==-1) return depth - 10;   // O wins
        if(w==2)  return 0;            // draw

        if(turnX){ // X's turn
            int best = INT_MIN;
            for(int pos: emptyCells(r)){
                r[pos] = 'X';
                best = max(best, minimax(r, false, depth+1, alpha, beta));
                r[pos] = ' ';
                alpha = max(alpha, best);
                if(beta <= alpha) break;
            }
            return best;
        } else { // O's turn
            int best = INT_MAX;
            for(int pos: emptyCells(r)){
                r[pos] = 'O';
                best = min(best, minimax(r, true, depth+1, alpha, beta));
                r[pos] = ' ';
                beta = min(beta, best);
                if(beta <= alpha) break;
            }
            return best;
        }
    }

    int bestMove(char who){
        // who is the side to move ('X' or 'O')
        bool turnX = (who=='X');
        int bestScore = turnX? INT_MIN : INT_MAX;
        int move = -1;
        for(int pos: emptyCells(b)){
            b[pos] = who;
            int score = minimax(b, !turnX, 0, INT_MIN/2, INT_MAX/2);
            b[pos] = ' ';
            if(turnX){ if(score>bestScore){ bestScore=score; move=pos; } }
            else{ if(score<bestScore){ bestScore=score; move=pos; } }
        }
        return move;
    }

    static bool place(array<char,9>& r, int pos, char side){
        if(pos<0||pos>=9||r[pos] != ' ') return false;
        r[pos]=side; return true;
    }

    static int askMove(const array<char,9>& r, char side){
        while(true){
            cout << "Player " << side << ", enter a cell (1-9): ";
            string s; if(!(cin>>s)) exit(0);
            if(s.size()==1 && s[0]>='1' && s[0]<='9'){
                int p = s[0]-'1';
                if(r[p]==' ') return p;
                cout << "Cell already taken. Try again.\n";
            } else {
                cout << "Invalid input. Try again.\n";
            }
        }
    }

    void playPVP(){
        reset();
        cout << "\n=== Tic-Tac-Toe: Player vs Player ===\n";
        drawBoard(b);
        char turn='X';
        while(true){
            int p = askMove(b, turn);
            place(b,p,turn);
            drawBoard(b);
            int w = winner(b);
            if(w==1){ cout << "X wins!\n"; break; }
            if(w==-1){ cout << "O wins!\n"; break; }
            if(w==2){ cout << "It's a draw.\n"; break; }
            turn = (turn=='X'?'O':'X');
        }
    }

    void playAI(){
        reset();
        cout << "\n=== Tic-Tac-Toe: Human vs AI (unbeatable) ===\n";
        // Choose marks
        while(true){
            cout << "Choose your mark (X goes first) [X/O]: ";
            string s; cin >> s; if(!cin) return;
            if(s.size()==1 && (s[0]=='X' || s[0]=='x' || s[0]=='O' || s[0]=='o')){
                human = (toupper(s[0])=='X') ? 'X' : 'O';
                ai    = (human=='X') ? 'O' : 'X';
                break;
            } else cout << "Please enter X or O.\n";
        }
        drawBoard(b);
        char turn='X';
        while(true){
            if(turn==human){
                int p = askMove(b, human);
                place(b,p,human);
            } else {
                cout << "AI is thinking...\n";
                int p = bestMove(ai);
                // Fallback (shouldn't happen): pick first empty
                if(p==-1){ for(int i=0;i<9;++i) if(b[i]==' '){ p=i; break; } }
                place(b,p,ai);
                cout << "AI plays at cell " << (p+1) << "\n";
            }
            drawBoard(b);
            int w = winner(b);
            if(w==1 || w==-1 || w==2){
                if(w==1)  cout << "X wins!\n";
                else if(w==-1) cout << "O wins!\n";
                else cout << "It's a draw.\n";
                break;
            }
            turn = (turn=='X'?'O':'X');
        }
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Game g; 
    while(true){
        cout << "\n==============================\n";
        cout << "        TIC-TAC-TOE\n";
        cout << "==============================\n";
        cout << "1) Player vs Player\n";
        cout << "2) Human vs AI (unbeatable)\n";
        cout << "3) Exit\n";
        cout << "Choose an option: ";
        int op; if(!(cin>>op)) break;
        if(op==1) g.playPVP();
        else if(op==2) g.playAI();
        else if(op==3){ cout << "Goodbye!\n"; break; }
        else cout << "Invalid option. Try again.\n";
    }
    return 0;
}
