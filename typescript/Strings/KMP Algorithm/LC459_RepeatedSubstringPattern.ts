function repeatedSubstringPattern(s: string): boolean {
    const lps: number[] = new Array(s.length).fill(0);
    let len = 0;
    let i = 1;
    while(i < s.length) {
        if(s[i] == s[len]) {
            ++len;
            lps[i] = len;
            ++i;
        }
        else if(len == 0) {
            lps[i] = 0;
            ++i;
        }
        else {
            len = lps[len - 1];
        }
    }
    let period = s.length - lps[s.length - 1];
    return lps[s.length - 1] > 0 && s.length % period == 0;
};
