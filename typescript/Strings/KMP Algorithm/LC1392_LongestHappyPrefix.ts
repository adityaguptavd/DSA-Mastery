function longestPrefix(s: string): string {
    const s_len = s.length;
    let i = 1, len = 0;
    const lps: number[] = new Array(s_len).fill(0);
    while(i < s_len) {
        if(s[i] === s[len]) {
            ++len;
            lps[i] = len;
            ++i;
        }
        else if(len === 0) {
            lps[i] = 0;
            ++i;
        }
        else {
            len = lps[len - 1];
        }
    }
    return s.slice(0, lps[s_len - 1]);
};
