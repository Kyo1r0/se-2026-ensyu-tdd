#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

class SegTree{
    public:
        SegTree(int n, int (*f)(int, int)){
            this->op = f;
            size = 1;
            while(size<n)size *=2;
            dat.assign(size*2,0);
        }

        void set(int p,int x){
            p += size;
            dat[p] = x;
            while(p >= 2){
                p /= 2;
                dat[p] = op(dat[2*p],dat[2*p + 1]);
            }
        }


        int prod(int l,int r){
            return prod(l,r,0,size,1);
        }

    private:
        int (*op)(int, int);
        int size;
        vector<int> dat;

        int prod(int l,int r,int a,int b,int u){
            if(b <=l || r <= a) return 0;
            if(l <= a && b <= r)return dat[u];
            int m = (a + b) /2;
            return op(prod(l,r,a,m,u*2),prod(l,r,m,b,u*2+1));
        }
};



