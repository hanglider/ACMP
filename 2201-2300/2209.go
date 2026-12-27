package main

import (
	"fmt"
	"math"
)

func main() {
	var a, b float64
	if _, err := fmt.Scan(&a, &b); err != nil {
		return
	}

	r := a + b + math.Sqrt(2*a*b)
	area := math.Pi * r * r

	fmt.Printf("%.6f\n", area)
}
