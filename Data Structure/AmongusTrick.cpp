struct Dsu
{
    vector<int> parent;
    vector<int> size, type;
    Dsu(int n)
    {
        parent.assign(n + 1, 0);
        size.assign(n + 1, 1);
        type.assign(n + 1, 0);
        for (int x = 0; x < n + 1; x++)
        {
            parent[x] = x;
        }
    }
    pair<int, int> getParent(int x)
    {
        if (parent[x] == x)
        {
            return {x, 0};
        }
        else
        {
            pair<int, int> p = getParent(parent[x]);
            parent[x] = p.first;
            type[x] ^= p.second;
            return {parent[x], type[x]};
        }
    }
    bool update(int a, int b)
    {
        pair<int, int> pa = getParent(a);
        pair<int, int> pb = getParent(b);
        if (pa.first != pb.first)
        {
            if (size[pa.first] < size[pb.first])
            {
                swap(pa, pb);
            }
            parent[pb.first] = pa.first;
            size[pa.first] += size[pb.first];
            type[pb.first] = pa.second ^ pb.second ^ 1;
            type[pa.first] = 0;
            return 1;
        }
        else
        {
            return pa.second != pb.second;
        }
    }
};
