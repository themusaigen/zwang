int main() {
bb0:
  int restrict_;
  restrict_ = 4;
  int int_;
  int_ = 2;
  int v0;
  int v2 = restrict_;
  int v3 = int_;
  int v4 = v2 / v3;
  int v5 = v4 == 2;
  int v0_0;
  int v1;
  if (v5) {
    goto bb1;
  } else {
    goto bb2;
  }
bb1:
  int v6 = int_;
  int v7 = v6 == 2;
  if (v7) {
    goto bb4;
  } else {
    goto bb5;
  }
bb2:
  v0_0 = 300;
  goto bb3;
bb3:
  int v8 = v0_0;
  v0 = v8;
  int v9 = v0;
  return v9;
bb4:
  v1 = 100;
  goto bb6;
bb5:
  v1 = 200;
  goto bb6;
bb6:
  int v10 = v1;
  v0_0 = v10;
  goto bb3;
}
