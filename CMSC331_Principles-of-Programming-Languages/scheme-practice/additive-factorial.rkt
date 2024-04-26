#lang scheme

;; Main function defined
(define (doit n)
  ;; Call Helper function to do tail recursion
  (doit-helper n 0)
)

  
;; Helper function is defined.
(define (doit-helper n acc)
  ;; Check if at the base case where n=0
  (if (= n 0)
      ;; Returns the accumulated value
      acc
      
      ;; Otherwise recursivly adds one lower
      (doit-helper (- n 1) (+ n acc))
   )
 )


;; Test to make sure that it is working
(printf "~a\n" (doit 9))