function platesBetweenCandles(s: string, queries: number[][]): number[] {
    function findLeftCandle(candles: number[][], key: number): number {
        let low = 0, high = candles.length - 1;

        while (low <= high) {
            const mid = low + Math.floor((high - low) / 2);

            if (candles[mid][0] > key) {
                high = mid - 1;
            } else if (candles[mid][0] < key) {
                low = mid + 1;
            } else {
                return mid;
            }
        }

        if (
            high + 1 >= 0 &&
            high + 1 < candles.length &&
            candles[high + 1][0] >= key
        ) {
            return high + 1;
        }

        return -1;
    }

    function findRightCandle(candles: number[][], key: number): number {
        let low = 0, high = candles.length - 1;

        while (low <= high) {
            const mid = low + Math.floor((high - low) / 2);

            if (candles[mid][0] < key) {
                low = mid + 1;
            } else if (candles[mid][0] > key) {
                high = mid - 1;
            } else {
                return mid;
            }
        }

        if (
            low - 1 >= 0 &&
            low - 1 < candles.length &&
            candles[low - 1][0] <= key
        ) {
            return low - 1;
        }

        return -1;
    }

    const sLen = s.length;
    const candles: number[][] = [];
    const output: number[] = [];

    let numPlates = 0;

    for (let i = 0; i < sLen; ++i) {
        if (s[i] === '*') {
            ++numPlates;
        } else {
            candles.push([i, numPlates]);
        }
    }

    for (const query of queries) {
        const leftCandle = findLeftCandle(candles, query[0]);
        const rightCandle = findRightCandle(candles, query[1]);

        if (
            leftCandle === -1 ||
            rightCandle === -1 ||
            leftCandle > rightCandle
        ) {
            output.push(0);
        } else {
            output.push(
                candles[rightCandle][1] - candles[leftCandle][1]
            );
        }
    }

    return output;
}
