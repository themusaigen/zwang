int main() {
bb0:
  int x;
  x = 3;
  int y;
  int v3 = x;
  int v4 = v3 == 4;
  int v0;
  int z;
  int z_0;
  int v1;
  int v2;
  if (v4) {
    goto bb1;
  } else {
    goto bb2;
  }
bb1:
  v0 = 4;
  goto bb3;
bb2:
  v0 = 5;
  goto bb3;
bb3:
  int v5 = v0;
  y = v5;
  int v6 = y;
  int v7 = v6 == 5;
  if (v7) {
    goto bb4;
  } else {
    goto bb5;
  }
bb4:
  int v8 = y;
  int v9 = v8 + 1;
  v1 = v9;
  goto bb6;
bb5:
  int v10 = x;
  int v11 = v10 + 1;
  v1 = v11;
  goto bb6;
bb6:
  int v12 = v1;
  z_0 = v12;
  int v13 = z_0;
  z = v13;
  int v14 = x;
  int v15 = y;
  int v16 = v14 == v15;
  if (v16) {
    goto bb7;
  } else {
    goto bb8;
  }
bb7:
  v2 = 0;
  goto bb9;
bb8:
  v2 = 1;
  goto bb9;
bb9:
  int v17 = v2;
  return v17;
}
