package main

import (
	"bufio"
	"bytes"
	"fmt"
	"os"
)

var result []byte
var prevResult []byte
var splitCount int

func main() {
	path := "07test.txt"
	file, err := os.Open(path)
	if err != nil {
		panic(err)
	}
	defer file.Close()

	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := scanner.Bytes()
		if len(result) == 0 && len(prevResult) == 0 {
			result = make([]byte, len(line))
			prevResult = make([]byte, len(line))
			copy(prevResult, line)
		}

		if !bytes.ContainsAny(line, "^S") {
			continue
		}

		fmt.Printf("\t%s\n", prevResult)
		fmt.Printf("+\t%s\n", line)

		for i, space := range line {
			switch space {
			case '.':
				if result[i] == 'S' {
					continue
				}
				result[i] = prevResult[i]
			case 'S':
				result[i] = 'S'
			case '^':
				if prevResult[i] == 'S' {
					if i > 0 && line[i-1] == '.' {
						result[i-1] = 'S'
						splitCount++
					}
					if i < len(line)-1 && line[i+1] == '.' {
						result[i+1] = 'S'
						splitCount++
					}
				} else {
					result[i] = '.'
				}
			default:
				panic("unreachable")
			}
		}
		fmt.Printf("=\t%s\n", result)
		fmt.Printf("= %d\n\n", splitCount)

		copy(prevResult, result)
	}
	fmt.Println(splitCount)
}
