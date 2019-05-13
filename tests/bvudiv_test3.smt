(set-logic QF_BV)
(set-info :smt-lib-version 2.0)

(declare-fun a () (_ BitVec 16))

(assert (= a (bvudiv #xffff #xffff)))

(check-sat)
(get-model)
;(count-models)
;(get-all-models)

