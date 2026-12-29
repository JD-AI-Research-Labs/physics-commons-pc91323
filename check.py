"""Independent finite checks for the overlap pair and the transfer template.

Run python3.11 -IB check.py with the accompanying Markdown files.
Only standard-library integer arithmetic is needed.
"""
from functools import lru_cache
from itertools import product
from pathlib import Path


def require(condition):
    if not condition:
        raise ValueError("verification failed")


def text_block(file):
    return (Path(__file__).with_name(file).read_text(encoding="utf-8")
            .split("~~~text\n", 1)[1].split("\n~~~", 1)[0].splitlines())


def scattered(word, subword):
    counts = [1] + [0] * len(subword)
    for letter in word:
        for i in range(len(subword) - 1, -1, -1):
            if letter == subword[i]:
                counts[i + 1] += counts[i]
    return counts[-1]


def verify_pair(first, second, order, length):
    require(set(first + second) == {"A", "B"})
    require(len(first) == len(second) == length)
    c = [(x == "A") - (y == "A") for x, y in zip(first, second)]
    require(sum(c[::2]) - sum(c[1::2]) == 2 ** order)
    for size in range(1, order + 1):
        for sub in product("AB", repeat=size):
            require(scattered(first, sub) == scattered(second, sub))
    print("order", order, "length", length, "counts", 2 ** (order + 1) - 2)
    return c


def pair_checks():
    u, v = text_block("overlap.md")
    require(u[:4] == v[-4:] == "ABBA")
    c = verify_pair(u, v, 5, 42)
    product_filter = [1]
    for b in (1, 5, 7, 9, 19):
        f = product_filter
        product_filter = [x - y for x, y in zip(f + [0]*b, [0]*b + f)]
    require(c == product_filter)
    require(all(sum(c[i::3]) == 0 for i in range(3)))
    x, y = u + "A" + v, v + "A" + u
    verify_pair(x, y, 6, 85)
    require(x[:4] == x[-4:] == "ABBA")
    a, b = x[:-4] + y, y + x[4:]
    require(a[:4] == b[-4:] == "ABBA")
    result = verify_pair(a, b, 7, 166)
    for shift in (43, 81):
        c = [i - j for i, j in zip(c + [0] * shift, [0] * shift + c)]
    require(result == c)


def divide(a, b):
    """Integer division by a monic polynomial. Lowest degrees come first."""
    require(b[-1] == 1)
    work = list(a)
    out = [0] * max(0, len(work) - len(b) + 1)
    for i in range(len(out) - 1, -1, -1):
        value = work.pop()
        out[i] = value
        if value:
            for j, entry in enumerate(b[:-1]):
                work[i+j] -= entry * value
    return out, work


@lru_cache(maxsize=None)
def phi_poly(q):
    f = [-1] + [0] * (q - 1) + [1]
    for j in range(1, q):
        if q % j == 0:
            f, rem = divide(f, phi_poly(j))
            require(not any(rem))
    return f


def transfer_checks():
    row, = text_block("transfer.md")
    poly = [{"+": 1, "0": 0, "-": -1}[letter] for letter in row]
    require(poly == poly[::-1])
    require(len(poly) == 63 and abs(poly[-1]) == 1)
    moments = [sum(t * i ** k for i, t in enumerate(poly)) for k in range(7)]
    require(moments == [0] * 6 + [-227381760])
    totient = list(range(10001))
    for p in range(2, len(totient)):
        if totient[p] == p:
            for m in range(p, len(totient), p):
                totient[m] -= totient[m] // p
    orders = []
    for q in range(1, 2 * 62 ** 2 + 1):
        if totient[q] <= 62:
            f = phi_poly(q)
            require(len(f) == totient[q] + 1)
            if not any(divide(poly, f)[1]):
                orders.append(q)
    require(orders == [1, 2, 4, 8])
    print("template moments", moments, "root orders", orders)
    # Round each summand up separately, including only non-dyadic orders.
    scale = 10 ** 12
    bound = sum(-(-(1 + (q % 2 == 0)) * scale // (q * totient[q]))
                for q in range(3, 10001) if q & (q - 1))
    require(bound * 1000 < 752 * scale)
    require(2 ** 6 * 63 * 1000 ** 12 < 1998 ** 12)
    print("scaled upper bound through 10000", bound, "scale", scale)


if __name__ == "__main__":
    pair_checks()
    transfer_checks()
