(set-logic QF_BV)
(set-info :smt-lib-version 2.0)

(declare-fun a () (_ BitVec 64))
(declare-fun b () (_ BitVec 64))

(assert (= a (_ bv18422743710865577592 64)))
(assert (= b #xffaabbcc12345678))

(check-sat)
(get-model)
