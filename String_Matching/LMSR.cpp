/*
Lexicographically Minimal String Rotation (LMSR) Algorithm
----------------------------------------------------------

- Given a string, find its lexicographically smallest cyclic rotation

Logic used is simple comparison + efficient skipping to avoid O(N^2)

ALGORITHM
---------
Representations:
- i => starts at 0, represents our current best shift starting point
- j => starts at 1, represents the shift we are comparing i with
- k => represents  how many characters compared.

- First concatenate s with itself, S = s + s
- Now as long as characters at index i + k and j + k are the same, keep incrementing k
- if S[i + k] is greater than S[j + k]
    - then all characters from i to i + k need not be considered as they have already been compared to all characters from 
    j to j + k
    - set i to i + k + 1, reset k to 0 and continue
- if S[i + k] is less than S[j + k]
    - then all characters from j to j + k need not be considered as they have already been compared to all characters from 
    i to i + k
    - set j to j + k + 1, reset k to 0 and continue
- if i == j at any point, set j = j + 1 to make sure i and j are different
- it terminates when i == N or j == N or k == N, ans will be min(i, j)

PSEUDOCODE
----------
- If S[i+k] == S[j+k], increment k.If S[i+k] > S[j+k], shift i is worse. Update i = i + k + 1. Reset k = 0.
- If S[i+k] < S[j+k], shift j is worse. Update j = j + k + 1. Reset k = 0.
- If i == j (because one pointer caught up to the other), increment j by 1 to ensure we are comparing two distinct shifts.
- The loop terminates when either i or j reaches N, or k reaches N. The answer is \min(i, j).  


use leetcode 3999 as an example problem to solve
*/

#include <bits/stdc++.h>

using namespace std;


string _LMSR(string &s){
    int N = s.size();

    string S = s + s;

    int i = 0, j = 1, k = 0;

    while(i < N && j < N && k < N){
        if(i == j){
            j++;
            continue;
        }

        if(S[i + k] == S[j + k]){
            k++;
        }
        else if(S[i + k] < S[j + k]){
            j = j + k + 1;
            k = 0;
        }
        else{
            i = i + k + 1;
            k = 0;
        }
    }

    return S.substr(min(i, j), N);
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s = "ntgwz";
    cout << _LMSR(s);
    return 0;
}