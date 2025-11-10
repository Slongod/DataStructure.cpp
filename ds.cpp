#include <bits/stdc++.h>
namespace ds
{
    using namespace std;

    template <typename T = int , typename Compare = std::less<T> , typename Sum = std::plus<T>>
    class Splay
    {
        static_assert(is_invocable_r_v<bool , Compare , T , T>);
        static_assert(is_invocable_r_v<T , Sum , T , T>);

        private:
        vector <T> val;
        vector <int> fa , size , cnt , sta;
        vector <vector<int>> son;
        int root , rcnt , tree_size;

        Compare cmp;
        int newnode(T v)
        {
            if (sta.empty()) {
                rcnt++; val.push_back(v);
                fa.push_back(0); size.push_back(1);
                cnt.push_back(1); son.push_back(vector<int>(2));
                return rcnt;
            } else {
                int ro = sta.back(); sta.pop_back();
                val[ro] = v; size[ro] = cnt[ro] = 1;
                fa[ro] = 0; son[ro] = vector<int>(2);
                return ro;
            }
        }
        void update(int ro){size[ro] = cnt[ro] + size[son[ro][0]] + size[son[ro][1]];}
        bool isroot(int ro){return ro == root;}
        int get(int ro){return son[fa[ro]][1] == ro;}
        void rotate(int ro)
        {
            int f = fa[ro] , gp = fa[f] , op = get(ro);
            son[f][op] = son[ro][!op]; fa[son[ro][!op]] = f;
            son[ro][!op] = f; fa[f] = ro; fa[ro] = gp;
            if (son[gp][1] == f){son[gp][1] = ro;}
            if (son[gp][0] == f){son[gp][0] = ro;}
            if (isroot(f)){root = ro;}
            update(f); update(ro);
        }
        void splay(int ro)
        {
            while(!isroot(ro)) {
                if (get(ro) == get(fa[ro]) and !isroot(fa[ro])) {
                    rotate(fa[ro]);
                } rotate(ro);
            }
        }
        void insert(int ro , T x)
        {
            if (cmp(x , val[ro])) {
                if (!son[ro][1]) {
                    son[ro][1] = newnode(x); cnt[son[ro][1]] = 1;
                    fa[son[ro][1]] = ro; update(son[ro][1]); update(ro); splay(son[ro][1]);
                } else {
                    insert(son[ro][1] , x);
                }
            } else if (cmp(val[ro] , x)) {
                if (!son[ro][0]) {
                    son[ro][0] = newnode(x); cnt[son[ro][0]] = 1;
                    fa[son[ro][0]] = ro; update(son[ro][0]); update(ro); splay(son[ro][0]);
                } else {
                    insert(son[ro][0] , x);
                }
            } else {
                cnt[ro]++; update(ro); splay(ro);
            }
        }
        void _erase(int ro)
        {
            if (!son[ro][1]) {
                root = son[ro][0];
                fa[son[ro][0]] = 0;
            } else {
                int t = son[ro][1];
                while(son[t][0]) {
                    t = son[t][0];
                } splay(t);
                son[t][0] = son[ro][0];
                fa[son[ro][0]] = t;
                update(t);
            } sta.push_back(ro);
        }
        bool erase(int ro , int fr , T x)
        {
            if (!ro){splay(fr); return false;}
            if (cmp(x , val[ro])) {
                return erase(son[ro][1] , ro , x);
            } else if (cmp(val[ro] , x)) {
                return erase(son[ro][0] , ro , x);
            } else {
                cnt[ro]--; update(ro); splay(ro);
                if (!cnt[ro]){_erase(ro);}
                return true;
            }
        }
        T kth(int ro , int k)
        {
            if (size[son[ro][1]] >= k) {
                return kth(son[ro][1] , k);
            } else if (size[son[ro][1]] + cnt[ro] < k) {
                return kth(son[ro][0] , k - size[son[ro][1]] - cnt[ro]);
            } else {
                splay(ro); return val[ro];
            }
        }
        int rank(int ro , T x)
        {
            if (!cmp(val[ro] , x)) {
                if (son[ro][1]) {
                    return rank(son[ro][1] , x);
                } else {
                    splay(ro); return 0;
                }
            } else {
                int tres = size[son[ro][1]] + cnt[ro];
                if (son[ro][0]) {
                    return rank(son[ro][0] , x) + tres;
                } else {
                    splay(ro); return tres;
                }
            }
        }
        int find(int ro , int fr , T x)
        {
            if (!ro){splay(fr); return 0;}
            if (cmp(x , val[ro])) {
                return find(son[ro][1] , ro , x);
            } else if (cmp(val[ro] , x)) {
                return find(son[ro][0] , ro , x);
            } else {
                splay(ro); return ro;
            }
        }
        T _pre(int ro)
        {
            splay(ro); int t = son[ro][1];
            while(son[t][0]){t = son[t][0];}
            splay(t); return val[t];
        }
        T _nxt(int ro)
        {
            splay(ro); int t = son[ro][0];
            while(son[t][1]){t = son[t][1];}
            splay(t); return val[t];
        }

        public:
        Splay() : val(1) , fa(1) , size(1) , cnt(1) , sta(0) , son(1 , vector<int>(2)) , root(0) , rcnt(0) , tree_size(0) {}
        void insert(T x)
        {
            if (!tree_size) {
                root = newnode(x);
            } else {
                insert(root , x);
            } tree_size++;
        }
        bool erase(T x)
        {
            assert(tree_size > 0);
            tree_size--;
            return erase(root , 0 , x);
        }
        T kth(int k)
        {
            assert(tree_size >= k and k >= 1);
            return kth(root , k);
        }
        int rank(T x)
        {
            return rank(root , x) + 1;
        }
        T pre(T x)
        {
            insert(x);
            int ro = find(root , 0 , x);
            assert(ro != 0); T res = _pre(ro);
            erase(x); return res;
        }
        T nxt(T x)
        {
            insert(x);
            int ro = find(root , 0 , x);
            assert(ro != 0); T res = _nxt(ro);
            erase(x); return res;
        }
    };
}