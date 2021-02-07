#!/usr/bin/env python3
from MK85 import *

def test1():

    s=MK85(verbose=0)
    #s=MK85(verbose=2)

    BIT_WIDTH=16

    a=s.BitVec('a', BIT_WIDTH)
    b=s.BitVec('b', BIT_WIDTH)

    s.add(And(a>=1, a<=20))
    s.add(And(b>=1, b<=20))

    s.add(s.Distinct([a,b]))

    s.add(a/b == s.BitVecConst(7,BIT_WIDTH))
    #s.add(a%b == s.BitVecConst(0,BIT_WIDTH))

    # enumerate all solutions:
    solutions=[]
    results=0
    while s.check():
        m = s.model()
        #print "%d %d" % (m["a"], m["b"])
        solutions.append((m["a"], m["b"]))

        # block current solution and solve again:
        s.add(expr.Not(And(a==m["a"], b==m["b"])))
        results=results+1

    #print "results total=", results
    #print sorted(solutions)
    assert results==3
    assert sorted(solutions)==[(7, 1), (14, 2), (15, 2)]

test1()

"""
must be

7 1
15 2
14 2
results total= 3
"""

