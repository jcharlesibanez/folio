// Turns pages at random in books of many sizes and checks, every frame, that the paper behaves.
#include "../src/book.h"
#include <QRandomGenerator>
#include <cstdio>

static int fails = 0;
static void check(bool ok, const char *what, double a = 0, double b = 0)
{
    if (!ok && ++fails <= 25) printf("FAIL %s (%.4f, %.4f)\n", what, a, b);
}
static double length(const BookModel::Curve &c)
{
    double l = 0;
    for (size_t k = 1; k < c.size(); ++k) l += std::hypot(c[k].x() - c[k - 1].x(), c[k].y() - c[k - 1].y());
    return l;
}
// how far curve a dips under curve b, looking straight down
static double dipX = 0, gutter = 0.8;
static double dip(const BookModel::Curve &a, const BookModel::Curve &b)
{
    double worst = 0;
    for (const auto &p : a) {
        if (std::abs(p.x()) < gutter) continue;            // upright in the gutter, where "under" means nothing
        for (size_t k = 1; k < b.size(); ++k) {
            const auto u = b[k - 1], v = b[k];
            const double lo = std::min(u.x(), v.x()), hi = std::max(u.x(), v.x());
            if (p.x() < lo || p.x() > hi || hi - lo < 1e-6) continue;
            const double y = u.y() + (v.y() - u.y()) * (p.x() - u.x()) / (v.x() - u.x());
            if (y - p.y() > worst) { worst = y - p.y(); dipX = p.x(); }
        }
    }
    return worst;
}
int main()
{
    QRandomGenerator rng(5);
    double worstDip = 0, worstJump = 0, worstLen = 0; long frames = 0;
    for (int pages : { 1, 2, 3, 13, 115, 416, 1200 }) {
        BookModel b;
        b.setWidth(21.6); b.setHeight(27.9); b.setPages(pages);
        b.setBlock(std::max(0.55, std::min(5.5, 0.45 + pages * 0.0085)));
        gutter = 0.8 + 0.25 * std::max(0.55, std::min(5.5, 0.45 + pages * 0.0085));
        b.setOpen(1);
        if (pages > 100) b.jump(b.sheets() / 3);
        BookModel::Curve wasLeft, wasRight; int wasLanded = -1, wasResting = -1;
        for (int n = 0; n < 2500; ++n, ++frames) {
            if (rng.bounded(9) == 0) b.setGoal(b.goal() + (rng.bounded(100) < 55 + 20 * ((n / 600) % 2 ? -1 : 1) ? 1 : -1) * (rng.bounded(12) ? 1 : 5));
            if (rng.bounded(150) == 0) b.setGoal(rng.bounded(b.sheets() + 1));          // a long jump
            if (rng.bounded(60) == 0) b.grab(rng.bounded(2) ? 1 : -1);
            if (b.grabbed()) { b.drag(rng.bounded(44) - 22); if (rng.bounded(25) == 0) b.letGo(rng.bounded(200) - 100); }
            b.advance(1.0 / 60 * (0.5 + rng.generateDouble()));
            check(b.landed() >= 0 && b.resting() <= b.sheets(), "sheet count", b.landed(), b.resting());
            const auto left = b.resting(false, b.leftDepth(), b.width()), right = b.resting(true, b.rightDepth(), b.width());
            // stacks move smoothly from frame to frame
            if (wasLanded >= 0) {
                const double j = std::max(std::hypot(left.back().x() - wasLeft.back().x(), left.back().y() - wasLeft.back().y()), std::hypot(right.back().x() - wasRight.back().x(), right.back().y() - wasRight.back().y()));
                worstJump = std::max(worstJump, j);
            }
            wasLeft = left; wasRight = right; wasLanded = b.landed(); wasResting = b.resting();
            const BookModel::Flight *prev = nullptr;
            for (int s = b.landed(); s < b.resting();) {
                const auto *f = b.flight(s);
                check(f, "missing leaf", s);
                if (!f) break;
                s = f->end();
                check(s <= b.resting(), "leaves overlap", s, b.resting());
                if (prev) check(prev->t >= f->t, "leaves out of order", prev->t, f->t);
                prev = f;
                for (double z : { 0.0, 0.5, 1.0 }) {
                    const auto c = b.flying(*f, z);
                    worstLen = std::max(worstLen, std::abs(length(c) - b.width()));
                    for (int side : { 0, 1 }) {
                        if (side ? b.resting() >= b.sheets() : b.landed() == 0) continue;
                        const double d = dip(c, side ? right : left);
                        if (d > worstDip) { worstDip = d; printf("  %d pages: leaf at t=%.3f dips %.3f into the %s stack at x=%.2f, z=%.1f, spine %.0f deg, depths %.2f %.2f\n", pages, f->t, d, side ? "right" : "left", dipX, z, b.spineAngle(), b.leftDepth(), b.rightDepth()); }
                    }
                }
            }
        }
        if (b.grabbed()) b.letGo(0);
        for (int n = 0; n < 60 * 90 && b.moving(); ++n) b.advance(1.0 / 60);
        check(!b.moving() && b.landed() == b.goal() && b.resting() == b.goal(), "did not settle", b.landed(), b.goal());
        // closed, everything lies flat inside the covers
        b.setOpen(0);
        const auto c = b.resting(true, b.rightDepth(), b.width());
        check(std::abs(c.back().y() - c.front().y()) < 1e-3, "closed book not flat", c.front().y(), c.back().y());
        check(std::abs(b.frontAngle()) < 1e-6 && std::abs(b.spineAngle()) < 1e-6, "closed cover not shut", b.frontAngle());
    }
    printf("%ld frames; leaf dips at most %.3f cm into a stack, leaf length off by %.3f cm, stacks move at most %.3f cm a frame\n", frames, worstDip, worstLen, worstJump);
    check(worstDip < 0.05, "leaf passes through a stack", worstDip);
    check(worstLen < 0.1, "leaf stretches", worstLen);
    printf(fails ? "%d checks failed\n" : "all good\n", fails);
    return fails != 0;
}
