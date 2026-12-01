function maxScore(s: string): number {
    let totalOnes = 0;
    let leftZeroes = 0;
    let leftOnes = 0;
    let maxScore = 0;

    const sLength = s.length;

    for (const c of s) {
        totalOnes += Number(c);
    }

    for (let splitIndex = 0; splitIndex <= sLength - 2; ++splitIndex) {
        if (s[splitIndex] === '0') {
            ++leftZeroes;
        } else {
            ++leftOnes;
        }

        const rightOnes = totalOnes - leftOnes;

        maxScore = Math.max(
            maxScore,
            leftZeroes + rightOnes
        );
    }

    return maxScore;
}
