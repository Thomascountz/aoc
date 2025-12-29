package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
)

type Result struct {
	Addition       int
	Multiplication int
}

func main() {
	path := "06.txt"
	file, err := os.Open(path)
	if err != nil {
		panic(err)
	}
	defer file.Close()

	scanner := bufio.NewScanner(file)

	var results []Result
	var total int

	for scanner.Scan() {
		opIdx := 0
		line := scanner.Text()
		for token := range strings.FieldsSeq(line) {
			switch token {
			case "+":
				total += results[opIdx].Addition
			case "*":
				total += results[opIdx].Multiplication
			default:
				operandInt, err := strconv.Atoi(token)
				if err != nil {
					panic(err)
				}

				if opIdx >= len(results) {
					results = append(results, Result{Addition: operandInt, Multiplication: operandInt})
				} else {
					results[opIdx].Addition += operandInt
					results[opIdx].Multiplication *= operandInt
				}
			}
			opIdx++
		}
	}

	if err := scanner.Err(); err != nil {
		panic(err)
	}

	fmt.Println(total)
}
