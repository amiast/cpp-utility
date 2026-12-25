# from kotone.misc.polygon import *
# https://github.com/amiast/cpp-utility

def line_segment_cross(o, a, b):
    """ Returns the cross product of oa and ob. """
    return (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0])

def line_segment_contains(p, q, point):
    """ Returns whether line segment pq contains the point. """
    return (point[0] - p[0]) * (point[0] - q[0]) + (point[1] - p[1]) * (point[1] - q[1]) <= 0

def polygon_contains(polygon, point):
    """ If the point is inside, returns 1; on boundary, returns 0; outside, returns -1.
        Reference: https://info.atcoder.jp/entry/algorithm_lectures/polygon
    """
    n = len(polygon)
    s = 0
    for i in range(n):
        a = polygon[i]
        b = polygon[(i + 1) % n]
        c = line_segment_cross(a, b, point)
        if c == 0 and line_segment_contains(a, b, point):
            return 0
        s += c > 0 and a[1] <= point[1] < b[1]
        s -= c < 0 and a[1] > point[1] >= b[1]
    return 1 if s != 0 else -1

def convex_polygon_contains(polygon, point):
    """ If the point is inside, returns 1; on boundary, returns 0; outside, returns -1.
        Requires polygon to be a CCW representation of a non-degenerate convex polygon.
        Reference: https://info.atcoder.jp/entry/algorithm_lectures/convex_polygon
    """
    if point == polygon[0]:
        return 0
    n = len(polygon)
    o = polygon[0]
    a = polygon[1]
    b = polygon[-1]
    s = line_segment_cross(o, a, point)
    t = line_segment_cross(o, b, point)
    if s < 0 or t > 0:
        return -1
    if s == 0 and line_segment_contains(o, a, point):
        return 0
    if t == 0 and line_segment_contains(o, b, point):
        return 0
    l = 1
    r = n - 1
    while l + 1 < r:
        m = (l + r) // 2
        a = polygon[m]
        if line_segment_cross(o, a, point) >= 0:
            l = m
        else:
            r = m
    a = polygon[l]
    b = polygon[r]
    c = line_segment_cross(a, b, point)
    return 1 if c > 0 else 0 if c == 0 else -1
