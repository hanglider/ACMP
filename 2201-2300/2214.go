package main

import (
	"bufio"
	"os"
	"strings"
)

func main() {
	reader := bufio.NewReader(os.Stdin)
	line, _ := reader.ReadString('\n')
	s := strings.TrimSpace(line)
	if s == "" {
		return
	}

	n := len(s)
	m := n / 2
	d := make([]int, n)
	for i := 0; i < n; i++ {
		d[i] = int(s[i] - '0')
	}

	s1PrefixSum := make([]int, m+1)
	for i := 0; i < m; i++ {
		s1PrefixSum[i+1] = s1PrefixSum[i] + d[i]
	}
	s1TotalOriginal := s1PrefixSum[m]

	s2PrefixSum := make([]int, m+1)
	for i := m; i < n; i++ {
		s2PrefixSum[i-m+1] = s2PrefixSum[i-m] + d[i]
	}

	found := false
	res := make([]byte, n)

	for i := n - 1; i >= 0; i-- {
		for v := d[i] + 1; v <= 9; v++ {
			var s1, needed, rem int
			if i < m {
				s1 = s1PrefixSum[i] + v
				needed = s1
				rem = m
			} else {
				s1 = s1TotalOriginal
				needed = s1 - (s2PrefixSum[i-m] + v)
				rem = (n - 1) - i
			}

			if needed >= 0 && needed <= 9*rem {
				for k := 0; k < i; k++ {
					res[k] = byte(d[k] + '0')
				}
				res[i] = byte(v + '0')

				if i < m {
					for k := i + 1; k < m; k++ {
						res[k] = '0'
					}
					curNeeded := s1
					for k := m; k < n; k++ {
						r := (n - 1) - k
						take := 0
						if curNeeded > 9*r {
							take = curNeeded - 9*r
						}
						res[k] = byte(take + '0')
						curNeeded -= take
					}
				} else {
					curNeeded := needed
					for k := i + 1; k < n; k++ {
						r := (n - 1) - k
						take := 0
						if curNeeded > 9*r {
							take = curNeeded - 9*r
						}
						res[k] = byte(take + '0')
						curNeeded -= take
					}
				}
				found = true
				break
			}
		}
		if found {
			break
		}
	}

	out := bufio.NewWriter(os.Stdout)
	if !found {
		for i := 0; i < n; i++ {
			res[i] = '0'
		}
		res[m-1] = '1'
		res[n-1] = '1'
	}
	out.Write(res)
	out.WriteByte('\n')
	out.Flush()
}
