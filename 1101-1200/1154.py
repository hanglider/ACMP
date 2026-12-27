print('Good' if all(x and int(x) < 256 for x in input().split('.')) else 'Bad')
