bool pointOnSegment(Pt p, Lt l) { // 端点也算作在直线上
    return sign(cross(p, l.a, l.b)) == 0 && min(l.a.x, l.b.x) <= p.x && p.x <= max(l.a.x, l.b.x) &&
           min(l.a.y, l.b.y) <= p.y && p.y <= max(l.a.y, l.b.y);
}

bool pointOnSegment(Pt p, Lt l) { // 端点不算
    return sign(cross(p, l.a, l.b)) == 0 && sign(dot(l.a, l.b, p)) < 0;
}
