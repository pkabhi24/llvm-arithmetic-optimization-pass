define i32 @add_nonzero(i32 %x) {
entry:
  %result = add i32 %x, 5
  ret i32 %result
}

define i32 @mul_nonidentity(i32 %x) {
entry:
  %result = mul i32 %x, 2
  ret i32 %result
}
