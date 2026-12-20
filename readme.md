# 若干数据结构
## Splay
- 定义方式：
    ```
    ds::Splay <T , cmp , sum> tree;
    ```
    定义一棵名为 tree 的 Splay。其中，T 是存储的数据类型，cmp 是比较方式，sum 是求和方式。
- 成员函数：
    - `void insert(T x)` 向 Splay 中插入 x。
    - `bool erase(T x)` 从 Splay 中删除 x，若成功删除返回 `true`，若 x 不存在返回 `false`。
    - `T kth(int k)` 返回排名第 k 的**元素值**。
    - `int rank(T x)` 返回 x 在 Splay 中的排名，不要求 x 在 Splay 中存在
    - `T pre(T x)` 及 `T nxt(T x)`，返回 Splay 中元素 x 的前驱/后继，不要求元素 x 在 Splay 中存在。
- 特性：
    - 无已知特性。
- TODO：
    - 实现求和。

## 许可证 / License

本项目采用 [MITNC-1.0](LICENSE) 许可证。
