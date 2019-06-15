(set-logic QF_BV)
(set-info :smt-lib-version 2.0)

(declare-fun a () (_ BitVec 64))
(declare-fun b () (_ BitVec 64))

(assert (= a #x0000000000000001))

(assert (= b (bvshl a #x000000000000003f)))

(check-sat)
(get-model)

