
using namespace std;

//A58: 区間最大値
void SolveA58(istream& cin,ostream& cout){
    int n,q;
    cin >> n >> q;

    SegTree seg(n,[](int a,int b){return max(a,b);},0);
    for(int i=0;i<q;i++){
        int que;
        cin >> que;
        if(que == 1){
            int pos,x;
            cin >> pos >> x;
            pos--;
            seg.set(pos,x);
        }else{
            int l,r;
            cin >> l >> r;
            l--,r--;
            cout << seg.prod(l,r) << endl;
        }
    }
}

//A59: 区間和
void SolveA59(istream& cin,ostream& cout){
    int n,q;
    cin >> n >> q;

    SegTree seg(n,[](int a,int b){return a+b;},0);
    for(int i=0;i<q;i++){
        int que;
        cin >> que;
        if(que == 1){
            int pos,x;
            cin >> pos >> x;
            pos--;
            seg.set(pos,x);
        }else{
            int l,r;
            cin >> l >> r;
            l--,r--;
            cout << seg.prod(l,r) << endl;
        }
    }

}