#lang scheme
(cons (cons 1 (cons 2 null)) null)
(list (list 1 2))

(cons (cons 1 null) (cons (cons 2 null) null))
(list (list 1) (list 2))

(cons (cons (cons 1 null) null) (cons (cons 2 null) null))
(list (list (list 1)) (list 2))

(cons (cons (cons 1 null) null) (cons (cons (cons 2 null) null) null))
(list (list (list 1)) (list( list 2)))

(cons 1 2)

(cons 1 (cons 2 3))


(define (sign n)
 (cond
   ((> n 0) "positive")
   ((< n 0) "negative")
   (else "zero")))

(sign 4)
(sign 0)
(sign -2.77)


(define (sign2 n)
  (if (> n 0)
      "positive"
      (if(< n 0)
         "negative"
         "zero")))

(sign2 4)
(sign2 0)
(sign2 -2.77)