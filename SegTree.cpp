#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

class SegTree{
    public:
        explicit SegTree(int n) : a(n,0){}

        void set(int p,int x){
            a[p] = x;
        }


        int prod(int l,int r)const{
            int sum = 0;
            for(int i=l;i<r;i++){
                sum += a[i];
            }

            return sum;
        }

    private:
        std::vector<int> a;
};



