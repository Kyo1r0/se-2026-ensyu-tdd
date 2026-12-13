#include <iostream>
#include <algorithm>
#include <vector>
#include <climits> 
#include <cassert>
using namespace std;

class SegTree{
    public:
        SegTree(int n, int (*f)(int, int),int indentity){
            this->op = f;
            this-> n = n;
            this-> e = indentity;
            size = 1;
            while(size<n)size *=2;
            dat.assign(size*2,e);
        }

        void set(int p,int x){
            assert(0 <= p && p < n);  
            p += size;
            dat[p] = x;
            while(p >= 2){
                p /= 2;
                dat[p] = op(dat[2*p],dat[2*p + 1]);
            }
        }


        int prod(int l,int r){
            assert(0 <= l && l <= r && r <= n);
            return prod(l,r,0,size,1);
        }

    private:
        int (*op)(int, int);
        int n;
        int e;
        int size;
        vector<int> dat;

        int prod(int l,int r,int a,int b,int u){
            if(b <=l || r <= a) return e;
            if(l <= a && b <= r)return dat[u];
            int m = (a + b) /2;
            return op(prod(l,r,a,m,u*2),prod(l,r,m,b,u*2+1));
        }
};



