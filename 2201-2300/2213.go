package main

import (
	"fmt"
)

func main() {
	var n int
	if _, err := fmt.Scan(&n); err != nil {
		return
	}

	res := make([]byte, 0)

	for i := 1; i <= n; i++ {
		if i%5 == 0 {
			res = res[:len(res)-4]
			if len(res) > 0 && res[len(res)-1] == 'V' {
				res[len(res)-1] = 'X'
			} else {
				res = append(res, 'V')
			}
		} else {
			res = append(res, 'I')
		}
	}

	fmt.Println(string(res))
}
