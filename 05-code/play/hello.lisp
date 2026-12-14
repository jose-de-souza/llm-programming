;;; hello.lisp — McCarthy's 1960 language, still alive.
;;;
;;; Run with any Common Lisp, e.g.:
;;;   sudo apt install sbcl        (or: brew install sbcl)
;;;   sbcl --script hello.lisp
;;;
;;; LISP's claim to fame: programs are made of the same stuff as data
;;; (lists), fifteen years before anyone said "homoiconic". McCarthy's
;;; paper defines the whole language in terms of seven primitives.

(format t "Hello, world!~%")

;; Recursion was LISP's native idiom when FORTRAN still had none.
;; This is close to how factorial appears in the 1960 paper:
(defun factorial (n)
  (if (= n 0)
      1
      (* n (factorial (- n 1)))))

(format t "factorial(10) = ~a~%" (factorial 10))

;; Code as data: build a list that LOOKS like code...
(defvar *expr* '(+ 1 2 3))
;; ...then run it. The program just manipulated itself as a value.
(format t "evaluating the list ~a gives ~a~%" *expr* (eval *expr*))
