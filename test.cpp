#include <iostream>
#include <vector>
#include <string>
#include<algorithm>
using namespace std;
class Solution {
public:
bool isSafe(vector<vector<char>>&board,int row,int col){
    int n = board.size();
    //i need to check three directions
    //horizontal
    for(int i=0;i<=col;i++){
       if(board[row][i]=="Q"){
        //means attack from another queen
        return false;
       }
    }
    //left upper diagonal
    int i = row-1;
    int j = col-1;
    while(i>=0 && j>=0){
        if(board[i][j]=="Q"){
            return false;
        }
        i--;
        j--;

    }
    int x =row-1;
    int y= col-1;
    while(x>=0 && y>=0){
        if(board[x][y]=="Q"){
            return false;

        }
        x++;
        y--;
    }
    return true;
}
void storeSolution(vector<vector<char>>&board,vector<vector<string>>&ans,int n){
    for(int row=0;row<n;row++){
        string output ="";
        for(int col=0;col<n;col++){
            vector<string>temp;
            char ch = board[row][col];
            output.push_back(ch);
        }
        temp.push_back(output);
    }
    ans.push_back(temp);
}
void solve(vector<vector<char>>&board,vector<vector<string>>&ans,int n,int col){
    //base case
    if(col>=n){
        storeSolution(ans,board,n);
        return;
    }
    for (int row=0;row<n;row++){
        isSafe(row,col,board){
            board[row][col]="Q";
            solve(board,ans,n,col+1);
            board[row][col] = ".";
        }
    }
}
vector<vector<string>>solveNQueens(int n){
    vector<vector<string>>ans;
    vector<vector<char>>board(n,vector<char>n,".");
    int col=0;
    int n =9;
    solve(board,ans,n,col);
    return ans;
}   
};
//optimized solution ----------->
class soln{
    public:
        unordered_map<int,bool>hzcheck;
        unordered_map<int,bool>updiacheck;
        unordered_map<int,bool>lwdiacheck;

        bool isSafe(int row,int col,vector<vector<char>>&board){
            if(hzcheck[row]== true){
                return false;
            } if(updiacheck[row-col]== true){
                return false;
            } if(lwdiacheck[row+col]== true){
                return false;
            }
        }
void storeSolution(vector<vector<char>>&board,vector<vector<string>>&ans,int n){
    for(int row=0;row<n;row++){
        string output ="";
        for(int col=0;col<n;col++){
            vector<string>temp;
            char ch = board[row][col];
            output.push_back(ch);
        }
        temp.push_back(output);
    }
    ans.push_back(temp);
}
void solve(vector<vector<char>>&board,vector<vector<string>>&ans,int n ,int col){
    //base-case
    if(col >=n){
        storeSolution(board,ans,n);
        return;
    }
    for(int row=0;row<n;row++){
        isSafe(row,col,board){
            board[row][col]=="Q";
            hzcheck[row]== true;
            updiacheck[row-col]== true;
            lwdiacheck[row+col]== true;
            solve(board,ans,n,col+1);
            board{row}{col}==".";
            hzcheck[row]== false;            
        }
    }
}vector<vector<string>>solveNQueens(int n){
    vector<vector<string>>ans;
    vector<vector<char>>board(n,vector<char>n,".");
    int col=0;
    int n =9;
    solve(board,ans,n,col);
    return ans;
}   
};
sudoku solver code ------------>
isSafe(vector<vector<string>>&board,int row,int col,int n){
    
}