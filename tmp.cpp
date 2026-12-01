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
		return root;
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

	void insertKeyVal(ll key,ll val){
		Node v;
		v.key = key;
		v.sm = v.mx = v.val = val;
		v.l = v.r = -1;
		v.sz = 1;
		v.prio = rng();
		nodes.PB(v);

		int idx = nodes.size()-1;
		if(root == -1) {
			root = idx;
			return;
		}

		auto[l,r] = split(root,key);
		auto[rl,rr] = split(r,key+1);
		int t = rl;
		if(t == -1) rl = idx;
		else{
			while(size(t) > 1&&nodes[t].prio < nodes[idx].prio){
				nodes[t].sz++;
				t = nodes[t].r;
			}
			nodes[t].sz++;
			nodes[idx].r = nodes[t].r;
			nodes[t].r = idx;
		}
		pull(idx);
		r = merge(rl,rr);
		root = merge(l,r);
	}

};