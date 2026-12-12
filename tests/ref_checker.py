#!/usr/bin/env python3
# Independent checker, to compare with ps_doctor.
# Usage: push_swap <numbers> | python3 tests/ref_checker.py <numbers>
# Prints "OK <ops>", "KO <ops>" or "Error".
import sys


def swap(s):
    if len(s) > 1:
        s[0], s[1] = s[1], s[0]


def rot(s):
    if s:
        s.append(s.pop(0))


def rrot(s):
    if s:
        s.insert(0, s.pop())


def push(src, dst):
    if src:
        dst.insert(0, src.pop(0))


def main():
    a = [int(x) for w in sys.argv[1:] for x in w.split()]
    b = []
    ops = sys.stdin.buffer.read().decode("latin-1").split("\n")
    if ops and ops[-1] == "":
        ops.pop()
    table = {
        "sa": lambda: swap(a), "sb": lambda: swap(b),
        "ss": lambda: (swap(a), swap(b)),
        "pa": lambda: push(b, a), "pb": lambda: push(a, b),
        "ra": lambda: rot(a), "rb": lambda: rot(b),
        "rr": lambda: (rot(a), rot(b)),
        "rra": lambda: rrot(a), "rrb": lambda: rrot(b),
        "rrr": lambda: (rrot(a), rrot(b)),
    }
    for op in ops:
        if op not in table:
            print("Error")
            return
        table[op]()
    print("OK" if not b and a == sorted(a) else "KO", len(ops))


main()
