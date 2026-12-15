# from kotone.misc.polygon import *
# https://github.com/amiast/cpp-utility

def polygon_contains(polygon, point):
    """ If the point is inside, returns 1; on boundary, returns 0; outside, returns -1.
        Reference: https://info.atcoder.jp/entry/algorithm_lectures/polygon
    """
    n = len(polygon)
    s = 0
    for i in range(n):
        a = polygon[i]
        b = polygon[(i + 1) % n]
        c = (b[0] - a[0]) * (point[1] - a[1]) - (b[1] - a[1]) * (point[0] - a[0])
        if c == 0 and min(a[0], b[0]) <= point[0] <= max(a[0], b[0]) and min(a[1], b[1]) <= point[1] <= max(a[1], b[1]):
            return 0
        s += c > 0 and a[1] <= point[1] < b[1]
        s -= c < 0 and a[1] > point[1] >= b[1]
    return 1 if s != 0 else -1
