define i32 @add_zero_right(i32 %x) {
entry:
  %result = add i32 %x, 0
  ret i32 %result
}

define i32 @add_zero_left(i32 %x) {
entry:
  %result = add i32 0, %x
  ret i32 %result
}

define i32 @mul_one_right(i32 %x) {
entry:
  %result = mul i32 %x, 1
  ret i32 %result
}

define i32 @mul_one_left(i32 %x) {
entry:
  %result = mul i32 1, %x
  ret i32 %result
}
