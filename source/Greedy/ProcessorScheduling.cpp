// m 台機器、n 個工作，最小化最晚完工時間 (NP-hard)。LPT 近似: 耗時大的先做，交給最早空出來的機器
ll lpt_schedule(vector<ll> jobs, int m) {
    sort(jobs.rbegin(), jobs.rend());
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq; // {完工時間, 機器編號}
    for (int i = 0; i < m; i++) pq.push({0, i});
    for (ll t : jobs) {
        auto [done, id] = pq.top(); pq.pop();
        pq.push({done + t, id});
    }
    ll ans = 0;
    while (!pq.empty()) ans = max(ans, pq.top().first), pq.pop();
    return ans;
}
// 注意: 這只是近似解！工作可任意分給機器時，精確解是 NP-hard (N <= 20 才能狀壓 DP / 爆搜剪枝)
// 只有「工作依序、切成 <= m 段連續區間」才能對答案二分搜 + greedy 檢查 (見 Binary.cpp 常見 check)
