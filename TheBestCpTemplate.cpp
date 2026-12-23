// LIBRARIES
#include <bits/stdc++.h>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;

// TYPEDEF
typedef long long ll;
typedef long double ld;

typedef vector< ll > vll;
typedef pair< ll, ll > pll;
typedef vector< pll > vpll;

typedef set< ll > setll;
typedef unordered_set< ll > usetll;
typedef multiset< ll > msetll;

typedef map< ll, ll > mapll;
typedef unordered_map< ll, ll > umapll;
typedef map< string, ll > mapsll;

struct PairHash {
	size_t operator()(const pll& p) const {
		size_t h1 = hash<ll>{}(p.first);
		size_t h2 = hash<ll>{}(p.second);

		return h1^(h2+0x9e3779b97f4a7c15ULL
		           +(h1<<6)+(h1>>2));
	}
};
typedef unordered_map<pll, ll, PairHash> umap_pll;

typedef priority_queue< ll > pqmax;
typedef priority_queue<ll, vll, greater< ll > > pqmin;

typedef stack< ll > stll;
typedef queue< ll > qull;
typedef deque< ll > dqll;

// complex number: arg(c) for angle and polar(r,theta) for polar form
typedef complex< ll > cxll;

// indexed set
typedef tree<ll, null_type, less< ll >, rb_tree_tag,
             tree_order_statistics_node_update> Isetll;
// find_by_order returns an iterator to the element at a given position
// auto x = s.find_by_order(2);
// cout << *x << "\n"; // 7
// n order_of_key returns the position of a given element
// If the element does not appear in the set, we get the position that the element would have in the set
// cout << s.order_of_key(7) << "\n"; // 2

// MACROS
#define MOD 1000000007
#define PI (3.141592653589)
#define FOR(i,a,b) for(ll i = a; i < b; i++)
#define NESFOR(x,y) for(long long i = 0; i < x; i++) for(long long j = 0; j < y; j++)
#define GETLINE(str) getline(cin, s)

// pair
#define F first
#define S second
#define MP make_pair

// data structures
#define PB push_back
#define PoB pop_back
#define PF push_front
#define PoF pop_front

// vector
#define take(v) for(ll i = 0; i < v.size(); i++) cin>>v[i]
#define takeS(start,v) for(ll i = start; i < v.size(); i++) cin>>v[i]
#define show(v) for(auto x:v) cout<<x<<" ";
#define all(v) v.begin(),v.end()
#define rall(v) v.rbegin(),v.rend()

// funcitons
#define SORT(v) sort(v.begin(), v.end())
#define REV(v) reverse(v.begin(), v.end())
#define MAKE_PREFIX_ARRAY(v, pre) partial_sum(all(v), pre.begin())

// complex
#define X real()
#define Y imag()

// random number generator
mt19937 rng(67);

// ARRAY CLASSES
class SAQ { // Static Array Queries
public:
	ll n;
	vector<vpll> minTable, maxTable;
	vll logValues;

	void fill_sparse_table(vll &arr){
		n = arr.size();
		ll maxLog = std::log2(n)+1;

		minTable.resize(n, vpll(maxLog));
		maxTable.resize(n, vpll(maxLog));
		logValues.resize(n+1);

		// Precompute logarithms for each length
		for (int i = 2; i <= n; ++i)
			logValues[i] = logValues[i/2]+1;

		// Initialize the first column of minTable and maxTable with array values
		for (int i = 0; i < n; ++i) {
			minTable[i][0] = {arr[i],i};
			maxTable[i][0] = {arr[i],i};
		}

		// Build the sparse table
		for (int j = 1; (1LL<<j) <= n; ++j) {
			for (int i = 0; i+(1LL<<j) <= n; ++i) {
				minTable[i][j] = min(minTable[i][j-1], minTable[i+(1LL<<(j-1))][j-1]);
				maxTable[i][j] = max(maxTable[i][j-1], maxTable[i+(1LL<<(j-1))][j-1]);
			}
		}
	}

	pll rangeMinQuery(ll L, ll R) {
		ll j = logValues[R-L+1];
		return min(minTable[L][j], minTable[R-(1LL<<j)+1][j]);
	}

	pll rangeMaxQuery(ll L, ll R) {
		ll j = logValues[R-L+1];
		return max(maxTable[L][j], maxTable[R-(1LL<<j)+1][j]);
	}
};

class FenwickTree { // Binary Index Tree
public:
	vll FenwickTreeArr;
	ll n;
	vll &arr;

	// Update the FenwickTree at index i by adding delta
	void _updateByAdding(ll i, ll delta) {
		while (i <= n) {
			FenwickTreeArr[i] += delta;
			i += i& -i;     // Move to next
		}
	}

	void updateArrByAdding(ll i, ll delta) {
		arr[i] += delta;
		_updateByAdding(i+1, delta);
	}

	void fill(vll &arr){
		for (ll i = 1; i <= n; ++i) {
			_updateByAdding(i, arr[i-1]);
		}
	}

	FenwickTree(vll &arr) : arr(arr), n(arr.size()) {
		FenwickTreeArr.resize(n+1, 0);
		fill(arr);
	}

	// Get the prefix sum from 1 to i
	ll prefixSum(ll i) const {
		ll sum = 0;
		while (i > 0) {
			sum += FenwickTreeArr[i];
			i -= i& -i;     // Move to parent
		}
		return sum;
	}

	// Get the sum of elements in range [l, r]
	ll rangeSumInclusive(ll l, ll r) const {
		return prefixSum(r+1)-prefixSum(l);
	}
};

class SegmentTree {
public:
	ll n;
	ll sz;
	vpll seg;         // {value, lazy}

	// Apply an addition to the entire node interval [L, R)
	void apply(ll node, ll L, ll R, ll value) {
		seg[node].F += (R-L)*value;
		seg[node].S += value;
	}

	// Push pending lazy update to children
	void push(ll node, ll L, ll R) {
		if (seg[node].S == 0||R-L == 1)
			return;

		ll mid = L+(R-L)/2;
		ll lazy = seg[node].S;

		apply(2*node, L, mid, lazy);
		apply(2*node+1, mid, R, lazy);

		seg[node].S = 0;
	}

	// Range addition: add value to [low, high)
	void _update(ll node, ll L, ll R,
	             ll low, ll high, ll value) {

		if (R <= low||high <= L)
			return;

		if (low <= L&&R <= high) {
			apply(node, L, R, value);
			return;
		}

		push(node, L, R);

		ll mid = L+(R-L)/2;

		_update(2*node, L, mid, low, high, value);
		_update(2*node+1, mid, R, low, high, value);

		seg[node].F = seg[2*node].F+seg[2*node+1].F;
	}

	// Range sum query: sum of [low, high)
	ll _query(ll node, ll L, ll R, ll low, ll high) {
		if (R <= low||high <= L)
			return 0;

		if (low <= L&&R <= high)
			return seg[node].F;

		push(node, L, R);

		ll mid = L+(R-L)/2;

		ll left = _query(2*node, L, mid, low, high);
		ll right = _query(2*node+1, mid, R, low, high);

		return left+right;
	}

	SegmentTree(const vll &arr) {
		sz = arr.size();
		n = 1;
		while (n < sz) n *= 2;

		seg.assign(2*n, {0, 0});

		for (ll i = 0; i < sz; i++)
			seg[n+i].F = arr[i];

		for (ll i = n-1; i >= 1; i--)
			seg[i].F = seg[2*i].F+seg[2*i+1].F;
	}

	void updateRangeByAddingToEachInclusively(ll low, ll high, ll value) {
		high++;
		if (low >= high||low < 0||high > sz)
			return;
		_update(1, 0, n, low, high, value);
	}

	ll rangeSumInclusive(ll low, ll high) {
		high++;
		if (low >= high||low < 0||high > sz)
			return 0;
		return _query(1, 0, n, low, high);
	}
};

class Treap {
public:
	struct Node {
		ll key, val;
		ll prio;
		int l, r;
		int sz;
		ll sm,mx;
		ll lazy;
	};

	vector<Node> nodes;
	int root = -1;

	int size(int t) {
		return t == -1 ? 0 : nodes[t].sz;
	}
	ll summ(int t){
		return t == -1 ? 0 : nodes[t].sm;
	}
	ll maxx(int t){
		return t == -1 ? LLONG_MIN : nodes[t].mx;
	}

	void apply_lazy(int i, ll lazy){
		if(i == -1) return;
		nodes[i].lazy += lazy;
		nodes[i].sm += nodes[i].sz*lazy;
		nodes[i].val += lazy;
		nodes[i].mx += lazy;
	}

	void pull(int i){
		nodes[i].sz = 1+size(nodes[i].l)+size(nodes[i].r);
		nodes[i].sm = nodes[i].val+summ(nodes[i].l)+summ(nodes[i].r);
		nodes[i].mx = (ll)max({nodes[i].val,maxx(nodes[i].l),maxx(nodes[i].r)});
	}

	void push(int i){
		if(nodes[i].lazy != 0){
			ll lazy = nodes[i].lazy;
			int l = nodes[i].l, r = nodes[i].r;
			apply_lazy(l,lazy);
			apply_lazy(r,lazy);
			nodes[i].lazy = 0;
		}
	}

	pair<int,int> split(int i, ll key) {
		if (i == -1) return {-1, -1};

		push(i);
		if (nodes[i].key < key) {
			auto [rl,rr] = split(nodes[i].r,key);
			nodes[i].r = rl;
			pull(i);
			return {i,rr};
		}
		else {
			auto [ll,lr] = split(nodes[i].l,key);
			nodes[i].l = lr;
			pull(i);
			return {ll,i};
		}
	}

	int merge(int left, int right){
		if (left == -1) return right;
		if (right == -1) return left;

		if (nodes[left].prio > nodes[right].prio) {
			push(left);
			nodes[left].r = merge(nodes[left].r, right);
			pull(left);
			return left;
		} else {
			push(right);
			nodes[right].l = merge(left, nodes[right].l);
			pull(right);
			return right;
		}
	}

	array<int,3> splitSubTreap(ll key1,ll key2){
		auto[l,r] = split(root,key1);
		auto[rl,rr] = split(r,key2+1);
		return {l,rl,rr};
	}

	int mergeSubTreap(array<int,3> arr){
		arr[1] = merge(arr[1],arr[2]);
		root = merge(arr[0],arr[1]);
		return root;
	}

	bool isVal(ll key){
		auto arr = splitSubTreap(key,key);
		bool b = (arr[1] != -1);
		mergeSubTreap(arr);
		return b;
	}

	int deleteSubTreap(ll key1,ll key2){
		auto arr = splitSubTreap(key1,key2);
		root = merge(arr[0],arr[2]);
		return arr[1];
	}

	pll querySubTreap(ll key1,ll key2){
		auto arr = splitSubTreap(key1,key2);
		pll b = {summ(arr[1]),maxx(arr[1])};
		mergeSubTreap(arr);
		return b;
	}

	int orderOfKey(ll key){
		auto arr = splitSubTreap(key,key);
		int b = size(arr[0]);
		mergeSubTreap(arr);
		return b;
	}

	int findByOrder(int k){
		int x = root;

		while(x != -1){
			push(x);
			int leftSize = size(nodes[x].l);

			if(k < leftSize)
				x = nodes[x].l;
			else if(k == leftSize)
				return x;
			else {
				k -= leftSize+1;
				x = nodes[x].r;
			}
		}

		return x;
	}

	pll findBySum(int x,ll sum){

		while(x != -1){
			push(x);
			ll leftSum = summ(nodes[x].l);

			if(sum < leftSum)
				x = nodes[x].l;
			else if(sum <= leftSum+nodes[x].val)
				return {nodes[x].key,sum-leftSum};
			else {
				sum -= leftSum+nodes[x].val;
				x = nodes[x].r;
			}
		}
		return {-1,0};
	}

	void insertKeyVal(ll key,ll val){
		auto arr = splitSubTreap(key,key);
		if(arr[1] != -1){
			Node &v = nodes[arr[1]];
			v.val += val;
			v.sm = v.mx = v.val;
		}
		else {
			Node v;
			v.key = key;
			v.sm = v.mx = v.val = val;
			v.l = v.r = -1;
			v.sz = 1;
			v.lazy = 0;
			v.prio = rng();
			nodes.PB(v);
			arr[1] = nodes.size()-1;
		}
		mergeSubTreap(arr);
	}

};

class ImplicitTreap {
public:
	struct Node {
		ll val;
		int l, r;
		int sz;
		ll sm,mx;
		bool rev;
		ll lazy;
	};

	vector<Node> nodes;
	int root = -1;

	int size(int t){
		return t == -1 ? 0 : nodes[t].sz;
	}
	ll summ(int t){
		return t == -1 ? 0 : nodes[t].sm;
	}
	ll maxx(int t){
		return t == -1 ? LLONG_MIN : nodes[t].mx;
	}

	void apply_lazy(int i, ll lazy){
		if(i == -1) return;
		nodes[i].lazy += lazy;
		nodes[i].sm += nodes[i].sz*lazy;
		nodes[i].val += lazy;
		nodes[i].mx += lazy;
	}

	void pull(int i){
		nodes[i].sz = 1+size(nodes[i].l)+size(nodes[i].r);
		nodes[i].sm = nodes[i].val+summ(nodes[i].l)+summ(nodes[i].r);
		nodes[i].mx = (ll)max({nodes[i].val,maxx(nodes[i].l),maxx(nodes[i].r)});
	}

	void push(int i){
		if(nodes[i].rev){
			swap(nodes[i].l,nodes[i].r);
			nodes[i].rev = false;
			int l = nodes[i].l,r = nodes[i].r;
			if(l != -1) nodes[l].rev ^= 1;
			if(r != -1) nodes[r].rev ^= 1;
		}
		if(nodes[i].lazy != 0){
			ll lazy = nodes[i].lazy;
			int l = nodes[i].l, r = nodes[i].r;
			apply_lazy(l,lazy);
			apply_lazy(r,lazy);
			nodes[i].lazy = 0;
		}
	}

	pair<int,int> splitSize(int i, ll k) {
		if (i == -1) return {-1, -1};

		push(i);
		int leftSize = 1+size(nodes[i].l);
		if (leftSize <= k) {
			auto [rl,rr] = splitSize(nodes[i].r,k-leftSize);
			nodes[i].r = rl;
			pull(i);
			return {i,rr};
		}
		else {
			auto [ll,lr] = splitSize(nodes[i].l,k);
			nodes[i].l = lr;
			pull(i);
			return {ll,i};
		}
	}

	int merge(int left, int right){
		if (left == -1) return right;
		if (right == -1) return left;

		if (rng()%(size(left)+size(right)) < size(left)) {
			push(left);
			nodes[left].r = merge(nodes[left].r, right);
			pull(left);
			return left;
		} else {
			push(right);
			nodes[right].l = merge(left, nodes[right].l);
			pull(right);
			return right;
		}
	}

	array<int,3> splitSizeSubTreap(ll i, ll j){
		auto[l,r] = splitSize(root,j+1);
		auto[ll,lr] = splitSize(l,i);
		return {ll,lr,r};
	}

	int mergeSubTreap(array<int,3> arr){
		arr[1] = merge(arr[1],arr[2]);
		root = merge(arr[0],arr[1]);
		return root;
	}

	pll querySubTreap(int i,int j){
		auto arr = splitSizeSubTreap(i,j);
		pll b = {summ(arr[1]),maxx(arr[1])};
		mergeSubTreap(arr);
		return b;
	}

	void reverseSubTreap(int i,int j){
		auto arr = splitSizeSubTreap(i,j);
		nodes[arr[1]].rev = true;
		mergeSubTreap(arr);
	}

	void rangeUpdate(int i,int j,ll lazy){
		auto arr = splitSizeSubTreap(i,j);
		apply_lazy(arr[1],lazy);
		mergeSubTreap(arr);
	}

	int deleteSubTreap(ll val1,ll val2){
		auto arr = splitSizeSubTreap(val1,val2);
		root = merge(arr[0],arr[2]);
		return arr[1];
	}

	ll findByOrder(int k){
		auto arr = splitSizeSubTreap(k,k);
		ll val = nodes[arr[1]].val;
		mergeSubTreap(arr);
		return val;
	}

	void insertVal(ll val, int k){
		Node v{};
		v.val = val;
		v.rev = false;
		v.l = v.r = -1;
		v.sz = 1;
		v.sm = val;
		v.mx = val;
		v.lazy = 0;
		nodes.PB(v);

		int idx = nodes.size()-1;
		if(root == -1) {
			root = idx;
			return;
		}

		auto arr = splitSizeSubTreap(k,k);
		nodes[idx].r = arr[1];
		pull(idx);
		arr[1] = idx;
		mergeSubTreap(arr);
	}

	void replaceVal(ll val,int k){
		deleteSubTreap(k,k);
		insertVal(val,k);
	}

	void move(ll left,ll right,ll k){
		int cut = deleteSubTreap(left,right);
		auto [a,b] = splitSize(root,k);
		root = merge(merge(a,cut),b);
	}

	int findMax(){
		if(root == -1) return -1;

		ll mx = nodes[root].mx;
		int x = root;
		int order = 0;

		push(x);
		while(max(maxx(nodes[x].l), maxx(nodes[x].r)) == mx){
			if(maxx(nodes[x].r) == mx){
				order += 1+size(nodes[x].l);
				x = nodes[x].r;
			}
			else if(nodes[x].val == mx)
				break;
			else x = nodes[x].l;
			push(x);
		}
		return order+size(nodes[x].l);
	}
};

// NUMBER CLASSES
class ModularArithmetic {
public:
	ll maxn, mod;
	vll pow, fac, ifac;

	// Modular multiplication (overflow-safe)
	ll mul(ll a, ll b) {
		return (__int128)a*b%mod;
	}

	ModularArithmetic(ll maxnum, ll modnum, ll a = 0, bool build_fac = true, bool build_ifac = true, bool build_pow = false) {
		maxn = maxnum, mod = modnum;

		if(build_pow){
			pow.assign(maxn+1, 1);
			for (ll i = 1; i <= maxn; i++) {
				pow[i] = mul(pow[i-1], a);
			}
		}

		if(build_fac){
			fac.assign(maxn+1, 1);
			for (ll i = 1; i <= maxn; i++) {
				fac[i] = mul(fac[i-1], i);
			}
		}

		if(build_ifac){
			ifac.assign(maxn+1, 0);
			ifac[maxn] = invmod(fac[maxn]);
			for (ll i = maxn; i >= 1; i--) {
				ifac[i-1] = mul(ifac[i], i);
			}
		}
	}

	// Function to calculate A raised to power B modulo 'mod'
	ll mpow(ll A, ll B) {
		ll res = 1;
		A = A%mod;

		while (B) {
			if (B&1) {
				res = mul(res, A);
			}
			A = mul(A, A);
			B >>= 1;
		}
		return res;
	}

	// Function to calculate the inverse modulo of A with respect to 'mod'
	ll invmod(ll A) {
		return mpow(A, mod-2);
	}

	// Function to calculate the number of ways of choosing R objects out of N objects modulo 'mod'
	ll nCr(ll N, ll R) {
		if (N < 0||R < 0||N < R)     return 0;
		if (R == 0) return 1;

		return mul(mul(fac[N], ifac[R]), ifac[N-R]);
	}
};

// DISJOINT SET CLASS
class DSU {
public:
	vll parent, size;

	DSU(ll n){
		size = vll(n,1);
		parent = vll(n);
		FOR(i,0,n) parent[i] = i;
	}

	ll find(ll x){
		while(x != parent[x]) x = parent[x];
		return x;
	}

	void unite(ll a, ll b){
		a = find(a);
		b = find(b);
		if(size[a] < size[b]) swap(a,b);
		size[a] += size[b];
		parent[b] = a;
	}
};

// STRING CLASS
class StringMatchingAlgos {
public:
	string str;
	// z(i) is the length of the LCP (longest common prefix) of s and s[i..n−1]
	vll z_arr;  // z func [ZSearch]
	// p(i) is the length of the LPS (longest prefix suffix) of s[0..i]
	vll p_arr;  // prefix func [KMPSearch]

	StringMatchingAlgos(string strg, bool buildz = true, bool buildp = true) : str(strg){
		if(buildz) z_arr = buildZ(str);
		if(buildp) p_arr = buildP(str);
	}

	vll buildZ(string s) {
		ll n = s.size();
		vll z(n, 0);

		ll L = 0, R = 0;
		for (ll i = 1; i < n; ++i) {
			if (i <= R) {
				z[i] = min(R-i+1, z[i-L]);
			}
			while (i+z[i] < n&&s[z[i]] == s[i+z[i]]) {
				z[i]++;
			}
			if (i+z[i]-1 > R) {
				L = i;
				R = i+z[i]-1;
			}
		}
		return z;
	}

	vll buildP(string s) {
		ll n = s.size();
		vll p(n, 0);

		for (ll i = 1, j = 0; i < n; ++i) {
			while (j > 0&&s[i] != s[j])
				j = p[j-1];

			if (s[i] == s[j]) j++;
			p[i] = j;
		}
		return p;
	}

	// Z Algorithm: O(n+m)
	void ZSearch(const string& text, const string& pattern) {
		string concat = pattern+"$"+text;
		vll Z = buildZ(concat);
		ll m = pattern.size();
		for (ll i = m+1; i < Z.size(); ++i) {
			if (Z[i] == m) {
				cout<<"Pattern found at index "<<i-m-1<<"\n";
			}
		}
	}

	// KMP Algorithm: O(n+m)
	void KMPSearch(const string& text, const string& pattern) {
		ll n = text.size();
		ll m = pattern.size();
		vll lps = buildP(pattern);
		ll i = 0;     // Index for text
		ll j = 0;     // Index for pattern
		while (i < n) {
			if (pattern[j] == text[i]) {
				i++;
				j++;
			}
			if (j == m) {
				cout<<"Pattern found at index "<<i-j<<"\n";
				j = lps[j-1];
			} else if (i < n&&pattern[j] != text[i]) {
				if (j != 0) {
					j = lps[j-1];
				} else {
					i++;
				}
			}
		}
	}

};

class Trie {
public:
	vector<vll> trie;
	ll A; // alphabet size with 'a' as 0 idx and A+1 index for flag

	int getIdx(char c){
		return c-'a';
	}

	char getChr(int idx){
		return 'a'+idx;
	}

	void make_node(){
		trie.PB(vll(A+1));
	}

	Trie(ll n){
		A = n;
		make_node();
	}

	void insert(string s){
		ll idx = 0;
		FOR(i,0,s.size()){
			if(trie[idx][getIdx(s[i])] == 0) {
				make_node();
				trie[idx][getIdx(s[i])] = trie.size()-1;
			}
			idx = trie[idx][getIdx(s[i])];
		}
		trie[idx][A]++;
	}

	bool is_present(string s){
		ll idx = 0;
		FOR(i,0,s.size()){
			idx = trie[idx][getIdx(s[i])];
			if(idx == 0) return false;
		}
		return trie[idx][A] > 0;
	}

	void remove_one(string s){
		ll idx = 0;
		FOR(i,0,s.size()){
			idx = trie[idx][getIdx(s[i])];
		}
		trie[idx][A]--;
	}

	void remove_all(string s){
		ll idx = 0;
		FOR(i,0,s.size()){
			idx = trie[idx][getIdx(s[i])];
		}
		trie[idx][A] = 0;
	}

	void display(ll idx, string s){
		FOR(i,0,trie[idx][A]) cout<<s<<" ";
		FOR(i,0,A){
			if(trie[idx][i] != 0) display(trie[idx][i],s+(char)('a'+i));
		}
	}

};

class AhoCorasick {
public:
	Trie t;
	ll state;

	AhoCorasick(ll sz,vector<string> v) : t(sz){
		FOR(i,0,v.size()) t.insert (v[i]);
		finalize();
	}

	void finalize() {
		queue<array<ll,4> > q;
		q.push({0,0,0,0});

		while(size(q)) {
			auto [v,p,plink,pch] = q.front();
			q.pop();

			ll link = p == 0 ? 0 : t.trie[plink][pch];

			if(p != 0)
				t.trie[v][t.A] += t.trie[link][t.A];

			FOR(c,0,t.A) {
				if(!t.trie[v][c])
					t.trie[v][c] = t.trie[link][c];
				else
					q.push({t.trie[v][c],v,link,c});
			}
		}
	}

	void reset(){
		state = 0;
	}

	int parse(char c){
		state = t.trie[state][t.getIdx(c)];
		return t.trie[state][t.A];
	}
};

class RollingHash {
public:
	ll prime1 = MOD;
	ll prime2 = MOD+2;
	ModularArithmetic ma1,ma2;

	string str;
	vpll pre;

	RollingHash(ll maxnum, string s = "", bool buildPref = false) :
		ma1(maxnum, prime1, rng()%(prime1-256)+257,
		    false, false, true),
		ma2(maxnum, prime2, rng()%(prime2-256)+257,
		    false, false, true) {
		str = s;
		if(buildPref) buildPrefixHash(str);
	}

	void buildPrefixHash(string s){
		pre.assign(s.size(),{0,0});
		ll h1 = 0,h2 = 0;
		FOR(i,0,s.size()){
			h1 = (getVal(s[i])+ma1.mul(h1, ma1.pow[1]))%prime1;
			h2 = (getVal(s[i])+ma2.mul(h2, ma2.pow[1]))%prime2;
			pre[i] = {h1,h2};
		}
	}

	ll getVal(char c){
		return c-'A'+1;
	}

	pll calculateHash(string s){
		ll h1 = 0,h2 = 0;
		FOR(i,0,s.size()){
			ll p = s.size()-1-i;
			h1 = (h1+ma1.mul(getVal(s[i]), ma1.pow[p]))%prime1;
			h2 = (h2+ma2.mul(getVal(s[i]), ma2.pow[p]))%prime2;
		}
		return {h1,h2};
	}

	pll calculateHashFromPre(ll i, ll j){
		auto [aj,bj] = pre[j];
		auto [ai,bi] = (i > 0)?pre[i-1] : make_pair(0LL,0LL);
		ll fai = ma1.pow[j-i+1];
		ll fbi = ma2.pow[j-i+1];
		ll h1 = (aj-ma1.mul(ai, fai)+prime1)%prime1;
		ll h2 = (bj-ma2.mul(bi, fbi)+prime2)%prime2;

		return {h1, h2};
	}
};

// TREES
class TreesWithEulerTour {
public:
	ll n, root;
	vector<vll> &adj;
	vll eulerTour, first, last, depth, eulerDepth;
	SAQ saq;

	TreesWithEulerTour(vector<vll> &adj, ll root) : adj(adj), root(root), n(adj.size()){
		first.assign(n,-1);
		last.assign(n,-1);
		depth.assign(n,-1);

		fillEulerDFS(root);

		eulerDepth.resize(eulerTour.size());

		FOR(i,0,eulerTour.size())
		eulerDepth[i] = depth[eulerTour[i]];

		saq.fill_sparse_table(eulerDepth);
	}

	void fillEulerDFS(ll node, ll p = -1, ll d = 0){
		depth[node] = d;
		first[node] = last[node] = eulerTour.size();
		eulerTour.PB(node);
		for(auto x:adj[node]) if (x != p) {
				fillEulerDFS(x,node,d+1);
				last[node] = eulerTour.size();
				eulerTour.PB(node);
			}
	}

	ll getLCA(ll u, ll v) {
		ll L = min(first[u], first[v]);
		ll R = max(first[u], first[v]);

		auto [mn, idx] = saq.rangeMinQuery(L, R);
		return eulerTour[idx];
	}

	ll getDist(ll u, ll v){
		ll lca = getLCA(u,v);
		return depth[u]+depth[v]-2*depth[lca];
	}
};

class TreesWithBinaryLifting {
public:
	ll n, root;
	vector<vll> &adj;
	vll eulerTour, first, last, depth, eulerDepth;
	SAQ saq;

	vll &values;
	vector<vll> up, mn;
	ll LOG;

	TreesWithBinaryLifting(vector<vll> &adj, ll root, vll &values) : adj(adj), root(root), n(adj.size()), values(values){
		LOG = ceil(log2(n))+1;
		first.assign(n,-1);
		last.assign(n,-1);
		depth.assign(n,-1);
		up.assign(n, vll(LOG,-1));
		mn.assign(n, vll(LOG, LLONG_MAX));

		fillUsingDFS(root);

		eulerDepth.resize(eulerTour.size());
		FOR(i,0,eulerTour.size()) eulerDepth[i] = depth[eulerTour[i]];
		saq.fill_sparse_table(eulerDepth);
	}

	void fillUsingDFS(ll node, ll p = -1, ll d = 0){
		depth[node] = d;
		up[node][0] = p;
		mn[node][0] = values[node];

		FOR(j,1,LOG){
			ll mid = up[node][j-1];

			if (mid == -1) {
				up[node][j] = -1;
				mn[node][j] = mn[node][j-1];
			}
			else {
				up[node][j] = up[mid][j-1];
				mn[node][j] = min(mn[node][j-1], mn[mid][j-1]);
			}
		}

		first[node] = last[node] = eulerTour.size();
		eulerTour.PB(node);
		for(auto x:adj[node]) if (x != p) {
				fillUsingDFS(x,node,d+1);
				last[node] = eulerTour.size();
				eulerTour.PB(node);
			}
	}

	ll getLCA(ll u, ll v) {
		ll L = min(first[u], first[v]);
		ll R = max(first[u], first[v]);

		auto [mn, idx] = saq.rangeMinQuery(L, R);
		return eulerTour[idx];
	}

	ll getDist(ll u, ll v){
		ll lca = getLCA(u,v);
		return depth[u]+depth[v]-2*depth[lca];
	}

	bool isAncestorOf(ll u, ll v){
		return (first[u] <= first[v])&&(first[v] <= last[u]);
	}

	ll getMinUp(ll u, ll k) {
		ll ans = LLONG_MAX;

		for (int j = LOG-1; j >= 0; j--) {
			if (k&(1LL<<j)) {
				ans = min(ans,mn[u][j]);
				u = up[u][j];
			}
		}

		return ans;
	}

	ll getMinPath(ll u, ll v) {
		ll lca = getLCA(u,v);

		ll ans = values[lca];
		ans = min(ans,getMinUp(u,depth[u]-depth[lca]));
		ans = min(ans,getMinUp(v,depth[v]-depth[lca]));

		return ans;
	}

};

// CODE
void solve(){
	// code
}

int main(){
	// to make input output more efficient
	ios::sync_with_stdio(0);
	cin.tie(0);
	// for io using files
	FILE *fp = fopen("input.txt", "r");
	if(fp != NULL){
		freopen("input.txt", "r", stdin);
		freopen("output.txt", "w", stdout);
		srand(time(0));
		cout<<rand()<<endl;
	}
	ll t = 1;
	cin>>t;
	while(t--) {
		solve();
		cout<<endl;
	}
	return 0;
}