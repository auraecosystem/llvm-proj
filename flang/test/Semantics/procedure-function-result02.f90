! RUN: %python %S/test_errors.py %s %flang_fc1

function s(x) result(i)
  procedure(), pointer :: i
  ! ERROR: Actual argument for 'array=' may not be a procedure
  print *, size(S(dd))
end
