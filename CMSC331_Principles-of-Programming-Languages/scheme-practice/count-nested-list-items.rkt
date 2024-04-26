#lang scheme

(define (deepcount lst)
  
  ;; function definition goes here
  (cond
    ; check if list is empty if so returns
    ((null? lst) 0)

    ;Otherwise loops through remainder of list
    (else (cond
            ; checks if dealing with
            ; nested list or a actual variable
            ((list?(car lst)) (cond
                                 ; dealing with nested list so checks if
                                 ; empty, if so recursively call with next
                                 ((null? (car lst)) (deepcount (cdr lst)))         

                                 ; otherwise know list contains stuff so
                                 ; traverses through recursively adding
                                 ; then moves on to next element
                                 (else (+ (deepcount (car lst)) (deepcount (cdr lst))))
                                ))
            ; know at element so adds 1 to count
            ; and traverses lisy
            (else (+ 1 (deepcount (cdr lst))))
         )
       )
    )
  )

;; Test the function with a complex nested list
(printf "~a\n" (deepcount '(1 2 (3 (4 5) 6) 7)))