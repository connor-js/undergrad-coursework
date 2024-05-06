#lang scheme
;; CMSC 331 Spring 2024 assign5.ss, YOUR NAME, YOUR_ID@UMBC.EDU

(define (PASS . ARGS)
  ;; This is a a dummy function that takes any number of arguments and
  ;; always returns null.  You should replace calls to it with your
  ;; own scheme code.
  null)

;; problem one: shift-right and shift-left

(define (shift-right l)
  ;; conditional statement returns as is if there is one or no
  ;; elements in list
  (cond
    ((null? l) l)
    ((null? (cdr l)) l)
    ;; otherwise takes last item (1st of reversed) and then uses
    ;; same technique to remove last element then adds it after
    ;; found last
    (else (cons (car (reverse l)) (reverse(cdr (reverse l)))))
    ))


(define (shift-left l)
  ;; conditional statement returns as is if there is one or no
  ;; elements in list
  (cond
    ((null? l) l)
    ((null? (cdr l)) l)
    ;; otherwise combines list without 1st element with 1st
    ;; element as is
    (else(append (cdr l) (list(car l))))
    ))


;; problem three: zipper?, zip and unzip
;; defines the zipper? function
(define (zipper? l)
  (cond
    ;; checks if input is not a list
    ((not (list? l)) #f)
    ;; checks if list is empty
    ((null? l) #t)
    ;; checks each element of list
    (else
     (cond
       ;; check if current element is list with exactly two elements
       ((and (list? (car l)) (= (length (car l)) 2))
        ;; recursively checks rest of list
        (zipper? (cdr l)))
       ;; if element doesen't meet criteria returns #f
       (else #f)))
    ))

;; defines the zip function
(define (zip l1 l2)
  (cond
    ;; runs if l1 is empty
    ((null? l1) 
     (cond
       ;; checks if l2 also empty if so returns empty list
       ((null? l2) '())
       ;; pairs () with elements of l2
       (else (cons (list '() (car l2)) (zip l1 (cdr l2))))))
    ;; Otherwise if l2 is empty
    ((null? l2)
     ;; pairs elements of l1 with ()
     (cons (list (car l1) '()) (zip (cdr l1) l2)))
    ;; if neither is empty pairs elements and recursivly calls
    (else (cons (list (car l1) (car l2)) (zip (cdr l1) (cdr l2))))
    ))


;; defines the unzip function
(define (unzip l)
  ;; checks if list is empty
  (cond ((null? l)
         ;; returns two empty lists if so
         (list '() '()))
        (else
         ;; recursive call to process rest of list
         ;; append first and second elements of the current pair
         ;; to the lists from recursive call
         (list (cons (car (car l)) (car (unzip (cdr l))))
               (cons (car (cdr (car l))) (cadr (unzip (cdr l))))))))


(provide shift-left shift-right
	 zipper? zip unzip)


