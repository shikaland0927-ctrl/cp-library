#pragma once
// snippet: aho
template<ll char_size = 26, char margin = 'a'> struct AhoNode {
  vector<ll> nxt;
  ll exist, fail;
  vector<ll> exist_ids;
  AhoNode() : nxt(char_size, -1), exist(0), fail(-1) {}
};

template<ll char_size = 26, char margin = 'a'> struct AhoCorasick {
  vector<AhoNode<char_size, margin>> nodes;
  ll pattern_count;
  vector<ll> bfs_order;

  AhoCorasick(ll reserve_size = 0) : pattern_count(0) {
    if (reserve_size > 0) nodes.reserve(reserve_size + 1);
    nodes.eb(AhoNode<char_size, margin>());
  }

  ll add(const string &s) {
    ll now = 0;
    for (char c : s) {
      ll k = c - margin;
      if (nodes[now].nxt[k] == -1) {
        nodes[now].nxt[k] = nodes.size();
        nodes.eb(AhoNode<char_size, margin>());
      }
      now = nodes[now].nxt[k];
    }
    nodes[now].exist++;
    nodes[now].exist_ids.eb(pattern_count);
    return pattern_count++;
  }

  void build() {
    queue<ll> q;
    rep (i, char_size) {
      if (nodes[0].nxt[i] != -1) {
        nodes[nodes[0].nxt[i]].fail = 0;
        q.em(nodes[0].nxt[i]);
      } else {
        nodes[0].nxt[i] = 0;
      }
    }
    bfs_order.clear();
    bfs_order.eb(0);
    while (q.size()) {
      ll v = q.front(); q.pop();
      bfs_order.eb(v);
      rep (i, char_size) {
        ll u = nodes[v].nxt[i];
        if (u != -1) {
          nodes[u].fail = nodes[nodes[v].fail].nxt[i];
          nodes[u].exist += nodes[nodes[u].fail].exist;
          q.em(u);
        } else {
          nodes[v].nxt[i] = nodes[nodes[v].fail].nxt[i];
        }
      }
    }
  }

  ll operator()(ll v, char c) const { return nodes[v].nxt[c - margin]; }
  const AhoNode<char_size, margin> &operator[](ll v) const { return nodes[v]; }
  ll size() const { return nodes.size(); }
};
