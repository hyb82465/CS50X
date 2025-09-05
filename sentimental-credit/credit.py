from cs50 import get_int

n = get_int("Number: ")
m = n
total = 0

while n > 0:
    total += n // 10 % 10 * 2 // 10 + n // 10 % 10 * 2 % 10 + n % 10
    n //= 100
    z = total % 10

if z == 0 and (m // 10000000000000 == 34 or m // 10000000000000 == 37):
    print("AMEX")
elif z == 0 and (m // 1000000000000 == 4 or m // 1000000000000000 == 4):
    print("VISA")
elif z == 0 and m // 100000000000000 >= 51 and m // 100000000000000 <= 55:
    print("MASTERCARD")
else:
    print("INVALID")
