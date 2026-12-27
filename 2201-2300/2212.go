package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
)

var w *bufio.Writer

func solve(t, l int, p []int) {
	if t == 0 {
		for i, v := range p {
			if i > 0 {
				w.WriteByte('+')
			}
			w.WriteString(strconv.Itoa(v))
		}
		w.WriteByte('\n')
		return
	}
	for i := l + 1; i <= t; i++ {
		n := len(p)
		if n >= 2 && (p[n-2]+p[n-1]+i)%13 == 0 {
			continue
		}
		solve(t-i, i, append(p, i))
	}
}

func main() {
	var n int
	if _, err := fmt.Scan(&n); err != nil {
		return
	}
	w = bufio.NewWriter(os.Stdout)
	solve(n, 0, make([]int, 0, 15))
	w.Flush()
}
