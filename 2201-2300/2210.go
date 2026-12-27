package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
)

func main() {
	scanner := bufio.NewScanner(os.Stdin)
	scanner.Split(bufio.ScanWords)

	scanner.Scan()
	n, _ := strconv.Atoi(scanner.Text())

	h := make([]int, n)
	for i := 0; i < n; i++ {
		scanner.Scan()
		h[i], _ = strconv.Atoi(scanner.Text())
	}

	maxFriends := 0
	boysToTheRightWithHandshakes := 0

	for i := n - 1; i >= 0; i-- {
		currentFriends := h[i] + boysToTheRightWithHandshakes
		if currentFriends > maxFriends {
			maxFriends = currentFriends
		}
		if h[i] > 0 {
			boysToTheRightWithHandshakes++
		}
	}

	fmt.Println(maxFriends)
}
