package main

import (
	"bufio"
	"fmt"
	"os"
)

func main() {
	in := bufio.NewReader(os.Stdin)
	var n, p int
	fmt.Fscan(in, &n, &p)

	dp := make([]int64, 101)
	for i := range dp {
		dp[i] = -1
	}
	dp[100] = 0

	for i := 0; i < n; i++ {
		var f, t int
		fmt.Fscan(in, &f, &t)
		nextDp := make([]int64, 101)
		for j := range nextDp {
			nextDp[j] = -1
		}

		for s := 1; s <= 100; s++ {
			if dp[s] == -1 {
				continue
			}

			nsNo := s + p
			if nsNo > 100 {
				nsNo = 100
			}
			if dp[s] > nextDp[nsNo] {
				nextDp[nsNo] = dp[s]
			}

			nsYes := s - f
			if nsYes >= 1 {
				if dp[s]+int64(t) > nextDp[nsYes] {
					nextDp[nsYes] = dp[s] + int64(t)
				}
			}
		}
		dp = nextDp
	}

	var maxT int64 = 0
	for s := 1; s <= 100; s++ {
		if dp[s] > maxT {
			maxT = dp[s]
		}
	}
	fmt.Println(maxT)
}
