// Part 2 Black-Box ADT Hashing + Queue applications.
void keepStrictlyUnique(queue<int> &q) {
    HashMap freq;
    int n = (int)q.size();
    for (int i = 0; i < n; i++) {
        int x = q.front();
        q.pop();
        freq.put(x, freq.get(x) + 1);
        q.push(x);
    }
    for (int i = 0; i < n; i++) {
        int x = q.front();
        q.pop();
        if (freq.get(x) == 1) {
            q.push(x);
        }
    }
}

string firstUniqueStream(string stream) {
    HashMap freq;
    queue<char> q;
    string out;
    for (int i = 0; i < (int)stream.size(); i++) {
        int ch = (unsigned char)stream[i];
        int c = freq.get(ch) + 1;
        freq.put(ch, c);
        if (c == 1) q.push(stream[i]);
        while (!q.empty() && freq.get((unsigned char)q.front()) > 1) {
            q.pop();
        }
        out += q.empty() ? '#' : q.front();
    }
    return out;
}
