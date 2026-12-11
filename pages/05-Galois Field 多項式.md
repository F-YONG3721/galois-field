## $GF(2^n)$ 與多項式基底

在 $GF(2^n)$ 中，因為 $2^n$ 是合數（偶數沒有乘法反元素），不能直接做整數 $\bmod 2^n$，而是改將元素表示為**多項式基底 (Polynomial Basis)**：

$$A(x) = a_{n-1}x^{n-1} + a_{n-2}x^{n-2} + \dots + a_1x + a_0$$

- **最高次方 $< n$**：剛好對應電腦中的 **$n$ 個 Bits**（第 $0$ 到第 $n-1$ 位元）
- **係數 $a_i \in \{0, 1\}$**：建立在 $GF(2)$ 上，直接對應二進位位元

**對應範例（$GF(2^8)$）：$x^6 + x^4 + x + 1 \;\longleftrightarrow\; \texttt{01010011}$**

<div class="mt-2 bg-white/5 border border-white/10 rounded-lg px-4 py-2 text-sm [&_th]:!py-1 [&_td]:!py-1">

| 次方項 | $x^7$ | **$x^6$** | $x^5$ | **$x^4$** | $x^3$ | $x^2$ | **$x^1$** | **$x^0$** |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **二進位 Bit** | `0` | <span class="dark:text-emerald-400 font-bold">`1`</span> | `0` | <span class="dark:text-emerald-400 font-bold">`1`</span> | `0` | `0` | <span class="dark:text-emerald-400 font-bold">`1`</span> | <span class="dark:text-emerald-400 font-bold">`1`</span> |
| **對應多項式** | — | <span class="dark:text-emerald-400 font-bold">$x^6$</span> | — | <span class="dark:text-emerald-400 font-bold">$x^4$</span> | — | — | <span class="dark:text-emerald-400 font-bold">$x$</span> | <span class="dark:text-emerald-400 font-bold">$1$</span> |

</div>

---

## $GF(2^n)$ 運算規則

<div class="mt-2">

### 1. 乘法三步驟
1. **多項式展開**：依一般分配律乘開
2. **係數 $\bmod 2$**：偶數歸 `0`、奇數留 `1`（解決**係數 $> 1$**）
3. **對 $n$ 次不可約多項式 $m(x)$ 取餘數**：將次方壓回 $< n$（解決**次方溢位**）

</div>

<div class="grid grid-cols-12 gap-6 items-center mt-5">
<div class="col-span-5">

### 2. 加法與減法
- 係數 $\bmod 2$ $\;\Longrightarrow\;$ 等同 **XOR ($\oplus$)**
- 無進位，且**加減法完全相同**
- 每個元素的加法反元素就是自己

</div>
<div class="col-span-7 bg-white/5 border border-white/10 rounded-lg px-4 py-2 text-sm [&_th]:!py-1 [&_td]:!py-1">

| $a$ | $b$ | $(a+b)\bmod 2$ | $(a-b)\bmod 2$ | $a \oplus b$ |
|:---:|:---:|:---:|:---:|:---:|
| 0 | 0 | <span class="dark:text-emerald-400 font-bold">0</span> | <span class="dark:text-emerald-400 font-bold">0</span> | <span class="dark:text-emerald-400 font-bold">0</span> |
| 0 | 1 | <span class="dark:text-amber-400 font-bold">1</span> | <span class="dark:text-amber-400 font-bold">1</span> | <span class="dark:text-amber-400 font-bold">1</span> |
| 1 | 0 | <span class="dark:text-amber-400 font-bold">1</span> | <span class="dark:text-amber-400 font-bold">1</span> | <span class="dark:text-amber-400 font-bold">1</span> |
| 1 | 1 | <span class="dark:text-emerald-400 font-bold">0</span> | <span class="dark:text-emerald-400 font-bold">0</span> | <span class="dark:text-emerald-400 font-bold">0</span> |

</div>
</div>

---

## 尋找不可約多項式 $m(x)$：以 $GF(2^3)$ 為例

- **不可約多項式**：無法被因式分解（如同**質數**）；$3$ 次多項式共有 $2^3 = 8$ 種可能：

<div class="bg-white/5 border border-white/10 rounded-lg px-4 py-2 my-2 text-sm text-center">

$x^3$、$x^3+1$、$x^3+x$、$x^3+x+1$、$x^3+x^2$、$x^3+x^2+1$、$x^3+x^2+x$、$x^3+x^2+x+1$

</div>

**篩選規則（淘汰可分解者）：**
1. **必有常數項 $+1$**（否則可被 $x$ 整除，淘汰 4 個）：
   - ✕ $x^3$、$x^3+x$、$x^3+x^2$、$x^3+x^2+x$
2. **總項數必為奇數**（否則代 $x=1$ 為 $0$，可被 $x+1$ 整除，淘汰 2 個）：
   - ✕ $x^3+1 = (x+1)(x^2+x+1)$
   - ✕ $x^3+x^2+x+1 = (x+1)^3$

**僅剩 2 個不可約多項式**：$x^3 + x + 1$、**$x^3 + x^2 + 1$**（以下範例選用）

---

## $GF(2^3)$ 乘法範例：`111` $\times$ `111`

設定模式 $m(x) = x^3 + x^2 + 1 \;\Longrightarrow\;$ 降次規則 **$x^3 \equiv x^2 + 1$**

計算 $(x^2 + x + 1) \times (x^2 + x + 1)$：

1. **多項式展開**：
   $$x^4 + 2x^3 + 3x^2 + 2x + 1$$
2. **係數 $\bmod 2$**：
   $$x^4 + x^2 + 1$$
3. **降次代換**（遇到 $x^3$ 就換成 $x^2 + 1$）：
   $$x(x^3) + x^2 + 1 \equiv x(x^2 + 1) + x^2 + 1 = x^3 + x^2 + x + 1$$
   $$(x^2 + 1) + x^2 + x + 1 = (1+1)x^2 + x + (1+1) \equiv x$$

**結果**：`111` $\times$ `111` $=$ `010`（十進位 $7 \times 7 = 2$，成功壓回 3 Bits）

---

## $GF(2^3)$ 多項式加法表（係數 $\bmod 2$ / XOR）

> 主對角線全為 <span style="color:red">0</span>：任何多項式加上自己皆為 `0`，代表**每個元素的加法反元素就是自己**。

<div class="text-base [&_th]:!py-2 [&_td]:!py-2 [&_th]:!px-2 [&_td]:!px-2 whitespace-nowrap">

| $+$ | 0 | 1 | x | x+1 | x² | x²+1 | x²+x | x²+x+1 |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **0** | <span style="color:red">0</span> | 1 | x | x+1 | x² | x²+1 | x²+x | x²+x+1 |
| **1** | 1 | <span style="color:red">0</span> | x+1 | x | x²+1 | x² | x²+x+1 | x²+x |
| **x** | x | x+1 | <span style="color:red">0</span> | 1 | x²+x | x²+x+1 | x² | x²+1 |
| **x+1** | x+1 | x | 1 | <span style="color:red">0</span> | x²+x+1 | x²+x | x²+1 | x² |
| **x²** | x² | x²+1 | x²+x | x²+x+1 | <span style="color:red">0</span> | 1 | x | x+1 |
| **x²+1** | x²+1 | x² | x²+x+1 | x²+x | 1 | <span style="color:red">0</span> | x+1 | x |
| **x²+x** | x²+x | x²+x+1 | x² | x²+1 | x | x+1 | <span style="color:red">0</span> | 1 |
| **x²+x+1** | x²+x+1 | x²+x | x²+1 | x² | x+1 | x | 1 | <span style="color:red">0</span> |

</div>

---

## $GF(2^3)$ 多項式乘法表（模 $x^3 + x^2 + 1$）

> 非零元素每列皆有唯一的 <span style="color:red">1</span>（皆具乘法反元素）；右下角 **$(x^2+x+1)^2 = x$** 驗證上頁推導。

<div class="text-base [&_th]:!py-2 [&_td]:!py-2 [&_th]:!px-2 [&_td]:!px-2 whitespace-nowrap">

| $\times$ | 0 | 1 | x | x+1 | x² | x²+1 | x²+x | x²+x+1 |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **0** | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| **1** | 0 | <span style="color:red">1</span> | x | x+1 | x² | x²+1 | x²+x | x²+x+1 |
| **x** | 0 | x | x² | x²+x | x²+1 | x²+x+1 | <span style="color:red">1</span> | x+1 |
| **x+1** | 0 | x+1 | x²+x | x²+1 | <span style="color:red">1</span> | x | x²+x+1 | x² |
| **x²** | 0 | x² | x²+1 | <span style="color:red">1</span> | x²+x+1 | x+1 | x | x²+x |
| **x²+1** | 0 | x²+1 | x²+x+1 | x | x+1 | x²+x | x² | <span style="color:red">1</span> |
| **x²+x** | 0 | x²+x | <span style="color:red">1</span> | x²+x+1 | x | x² | x+1 | x²+1 |
| **x²+x+1** | 0 | x²+x+1 | x+1 | x² | x²+x | <span style="color:red">1</span> | x²+1 | **x** |

</div>

---

## $GF(2^3)$ 元素對照與反元素總表

<Transform :scale="0.9" origin="top center">

| 二進位 | 十進位 | 多項式 | 加法反元素 | 乘法反元素 |
|:---:|:---:|:---:|:---:|:---:|
| `000` | 0 | $0$ | 0 | 無 |
| `001` | 1 | $1$ | 1 | 1 ($1$) |
| `010` | 2 | $x$ | 2 | 6 ($x^2+x$) |
| `011` | 3 | $x+1$ | 3 | 4 ($x^2$) |
| `100` | 4 | $x^2$ | 4 | 3 ($x+1$) |
| `101` | 5 | $x^2+1$ | 5 | 7 ($x^2+x+1$) |
| `110` | 6 | $x^2+x$ | 6 | 2 ($x$) |
| `111` | 7 | $x^2+x+1$ | 7 | 5 ($x^2+1$) |

</Transform>
