#!/usr/bin/env python3
from MK85 import *

def tst1():
    s=MK85(verbose=0)
    #s=MK85(verbose=2)
    x1=s.BitVec('x1', 64)
    x2=s.BitVec('x2', 64)
    s.add(x1==1)
    s.add(x2==x1<<63)
    assert s.check()==True
    #print "tst1(): sat"
    m=s.model()
    #print "x1=0x%x" % m["x1"]
    #print "x2=0x%x" % m["x2"]
    assert m["x2"]==0x8000000000000000

tst1()
