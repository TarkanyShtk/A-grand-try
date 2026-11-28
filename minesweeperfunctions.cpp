#include <iostream>
#include <algorithm>
#include <random>
#include <cstdlib>
#include <string>
#include "minesweeperfunctions.h"

using namespace std;

int square[9][9],screen[9][9],
    X[8]={1,1,0,-1,-1,-1,0,1},Y[8]={0,-1,-1,-1,0,1,1,1};
int i,j,l,c,flag=0;

void initialization(){
    fill(&square[0][0],&square[0][0]+9*9,0);
    fill(&screen[0][0],&screen[0][0]+9*9,'.');
    // for(j=0;j<9;j++){
    //     for(i=0;i<9;i++){
    //         square[j][i]=0;'0  
    //         screen[j][i]='.';
    //     }
    // }
    boardassign();
}

void boardassign(){
    mt19937 gen(random_device{}());
    uniform_int_distribution<int> dist(0,8);
    for(int l=0;l<10;){
        i=dist(gen);
        j=dist(gen);
        if(square[j][i]!=-1){
            square[j][i]=-1;
            for(c=0;c<8;c++){
                if(j+Y[c]>=0 && i+X[c]>=0 && j+Y[c]<=8 && i+X[c]<=8 && square[j+Y[c]][i+X[c]]!=-1){
                    square[j+Y[c]][i+X[c]]+=1;
                }
            }
            l++;
        }
    }
} 

void demonstration(){
    system("cls");
    cout<<"MINESWEEPER 0.028"<<endl<<"BY :)TARKANY";
    cout<<endl<<endl<<endl<<endl<<endl<<endl<<endl<<endl;
    cout<<"[]-X--------[]"<<endl<<"Y  012345678 |"<<endl;
    for(j=0;j<9;j++){
        cout<<'|'<<j<<' ';
        for(i=0;i<9;i++){
            cout<<static_cast<char>(screen[j][i]);     
        }
        cout<<" |"<<endl;
    }
    cout<<"[]----------[]"<<endl;
}

namespace {
    // 读取整行并解析为 0~8 的坐标；返回 false 表示输入流已结束(EOF)
    bool readCoord(const char* prompt,int& out){
        cout<<prompt;
        string line;
        if(!getline(cin,line)) return false;
        if(line.size()==1 && line[0]>='0' && line[0]<='8'){
            out=line[0]-'0';
            return true;
        }
        out=-1;
        cout<<":( INVALID,INPUT A INTEGER (0~8)"<<endl;
        return true;
    }
}

int getinputX(){
    int x;
    while(1){
        if(!readCoord(":)INPUT THE X CANDIDATE>>",x)) return -1;
        if(x>=0) return x;
    }
}

int getinputY(){
    int y;
    while(1){
        if(!readCoord(":)INPUT THE Y CANDIDATE>>",y)) return -1;
        if(y>=0) return y;
    }
}

void clear(int x,int y){
    if((screen[y][x]=='.'||screen[y][x]=='?'||screen[y][x]=='!') && square[y][x]!=-1){
        screen[y][x]=square[y][x]+'0';
        if(!square[y][x]){
            for(int i=0;i<8;i++){
                if(y+Y[i]>=0 && x+X[i]>=0 && y+Y[i]<=8 && x+X[i]<=8){
                    clear(x+X[i],y+Y[i]);
                } 
            } 
        } 
    }
}   


int clickoutput(int x,int y){
    if(screen[y][x]=='.'||screen[y][x]=='?'||screen[y][x]=='!'){
        if(square[y][x]==-1){
            screen[y][x]='*';
            return 1;
        }else{
            if(!square[y][x]) clear(x,y);
            screen[y][x]=square[y][x]+'0';
            return 0; 
        }
    }
    return 0;
}

int markoutput(int x,int y){
    switch (screen[y][x]){
        case '.':{screen[y][x]='!'; return 0;}
        case '!':{screen[y][x]='?'; return 0;}
        case '?':{screen[y][x]='.'; return 0;}
        default:{cout<<":(An exposed cell doesn't need to be marked."<<endl;return 0;}
    }
}

int getoperation(int y,int x){
    string line;
    while(1){
        cout<<"INPUT [l] to click, [r] to flag/question/unmark or [0] to cancel this move.>>";
        if(!getline(cin,line)) return 0;   // EOF，安全退出
        if(line.size()==1){
            switch (line[0]){
                case 'l':return clickoutput(x,y);
                case 'r':return markoutput(x,y);
                case '0':return 0;             // 放弃本次坐标，棋盘保持不变
            }
        }
        cout<<":( Don't play with such a poor console app"<<endl;
    }
}

int condition(int flag){
    if(flag) return -1;
    int cnt=0;
    for(int y=0;y<9;y++){
        for(int x=0;x<9;x++){
            if(screen[y][x]=='.'||screen[y][x]=='!'||screen[y][x]=='?') cnt++;
        }
    }
    if(cnt==10) return 1;
    return 0;
}

int result(int flag){
    demonstration();
    if(flag==-1){
        cout<<"*_* _-_###BOOM###-_-___ *_*"<<'\n'<<":(YOU FAILED."<<endl;
    }
    else if(flag==1){
        cout<<"^w^ SPECTACULAR ^w^"<<'\n'<<"NOW THE COVERED LANDS CONTAIN ALL THE 10 BOMBS THAT YOU PERFECTLY MISSED"<<endl;
        cout<<":)WELL DONE."<<endl;
    }
    system("pause");
    
    return 0; 
}

void BOOT(){
    initialization();
    while(1){
        demonstration();
        int x=getinputX();       // 先问 X
        if(x<0) return;          // 输入流结束，直接退出
        int y=getinputY();       // 再问 Y
        if(y<0) return;
        flag=condition(getoperation(y,x));
        if(flag) break;
    }
    result(flag);
}