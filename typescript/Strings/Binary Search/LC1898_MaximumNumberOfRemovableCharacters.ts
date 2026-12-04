function maximumRemovals(s: string, p: string, removable: number[]): number {
    function isSubsequence(
        s: string,
        p: string,
        removedAt: number[],
        k: number
    ): boolean {
        const sLen = s.length;
        const pLen = p.length;

        let sIdx = 0;
        let pIdx = 0;

        while (sIdx < sLen && pIdx < pLen) {
            if (removedAt[sIdx] > k && s[sIdx] === p[pIdx]) {
                ++pIdx;
            }
            ++sIdx;
        }

        return pIdx === pLen;
    }

    const sLen = s.length;
    const remLen = removable.length;

    const removedAt: number[] = new Array(sLen).fill(Number.MAX_SAFE_INTEGER);

    for (let i = 0; i < remLen; ++i) {
        removedAt[removable[i]] = i + 1;
    }

    let low = 0, high = remLen;

    while (low < high) {
        const mid = low + Math.floor((high - low + 1) / 2);

        if (isSubsequence(s, p, removedAt, mid)) {
            low = mid;
        } else {
            high = mid - 1;
        }
    }

    return low;
}
