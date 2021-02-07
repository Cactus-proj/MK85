#!/usr/bin/env python3
from MK85 import *

# MK85 uses logical shift right for Python operator >>, so here is it as is...

def bitrev32(x):
    x = (x >> 16) | (x << 16)
    x = ((x & 0xFF00FF00) >> 8) | ((x & 0x00FF00FF) << 8)
    x = ((x & 0xF0F0F0F0) >> 4) | ((x & 0x0F0F0F0F) << 4)
    x = ((x & 0xCCCCCCCC) >> 2) | ((x & 0x33333333) << 2)
    x = ((x & 0xAAAAAAAA) >> 1) | ((x & 0x55555555) << 1)
    return x

def bitrev64_unoptimized(x):
    return (bitrev32(x & 0xffffffff) << 32) | bitrev32(x >> 32)

def bitrev64 (a):
    a = (a >> 32) ^ (a << 32)
    m = 0x0000ffff0000ffff
    a = ((a >> 16) & m) ^ ((a << 16) & ~m)
    m = 0x00ff00ff00ff00ff
    a = ((a >> 8) & m) ^ ((a << 8) & ~m)
    m = 0x0f0f0f0f0f0f0f0f
    a = ((a >> 4) & m) ^ ((a << 4) & ~m)
    m = 0x3333333333333333
    a = ((a >> 2) & m) ^ ((a << 2) & ~m)
    m = 0x5555555555555555
    a = ((a >> 1) & m) ^ ((a << 1) & ~m)
    return a

def tst1():
    s=MK85(verbose=0)
    x1=s.BitVec('x1', 64)
    s.add(bitrev64(bitrev64_unoptimized(x1))!=x1)
    if s.check():
        print ("tst1(): sat")
        m=s.model()
        print ("x1=0x%x" % m["x1"])

def tst2():
    s=MK85(verbose=0)
    x=s.BitVec('x', 32)
    s.add(bitrev32(bitrev32(x))!=x)
    assert s.check()==False

def tst3():
    s=MK85(verbose=0)
    x=s.BitVec('x', 64)
    s.add(bitrev64_unoptimized(bitrev64_unoptimized(x))!=x)
    assert s.check()==False

def tst4():
    s=MK85(verbose=0)
    x=s.BitVec('x', 64)
    s.add(bitrev64(bitrev64(x))!=x)
    assert s.check()==False

tst1()
tst2()
tst3()
tst4()

