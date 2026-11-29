function findLHS(nums: number[]): number {
    const freq = new Map<number, number>();
    for(const n of nums) {
        const curr_freq = freq.get(n) ?? 0;
        freq.set(n, curr_freq + 1);
    }
    let lhs = 0;
    for(const [n, f] of freq) {
        const maxNumFreq = freq.get(n + 1);
        if(maxNumFreq) {
            lhs = Math.max(
                lhs,
                f + maxNumFreq
            );
        }
    }
    return lhs;
};
