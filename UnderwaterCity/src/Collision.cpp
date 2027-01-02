#include "../include/Collision.h"
#include <cmath>
#include <cstddef>

static const float DEG = 3.14159265f / 180.0f;

static const float CAMERA_RADIUS = 0.35f;
static const float MIN_EYE_HEIGHT = 0.5f;    // same limit as Camera::update
static const float GROUND_HALF = 100.0f;     // SeaFloor quad: -100 .. +100
static const float STEP = 0.1f;              // longest movement checked at once
static const float MAX_SWEEP = 3.0f;         // a bigger jump is a reset

Collider MakeLathe(Vec3 pos, const Point2* points, int count)
{
    Collider c;
    c.shape = Collider::LATHE;
    c.pos = pos;
    c.yaw = c.tilt = c.pivotY = c.pivotZ = c.halfWidth = 0.0f;
    c.profile.assign(points, points + count);
    return c;
}

Collider MakePrism(Vec3 pos, float yaw, const Point2* points, int count,
                   float halfWidth)
{
    Collider c = MakeLathe(pos, points, count);
    c.shape = Collider::PRISM;
    c.yaw = yaw;
    c.halfWidth = halfWidth;
    return c;
}

Collider MakeBox(Vec3 center, float yaw, float width, float height, float depth)
{
    float w = width / 2.0f, h = height / 2.0f;
    const Point2 rect[] = { { -w, -h }, { w, -h }, { w, h }, { -w, h } };
    return MakePrism(center, yaw, rect, 4, depth / 2.0f);
}

// Signed distance from (a, b) to the polygon (negative inside) and the
// outward direction. For a lathe, edges lying on the axis are not surfaces.
static float PolygonDistance(const std::vector<Point2>& p, bool lathe,
                             float a, float b, float& na, float& nb)
{
    float best = 1e30f, ca = 0.0f, cb = 0.0f, ea = 0.0f, eb = 1.0f;
    bool inside = false;

    for (size_t i = 0, j = p.size() - 1; i < p.size(); j = i++)
    {
        if ((p[i].b > b) != (p[j].b > b) &&
            a < (p[j].a - p[i].a) * (b - p[i].b) / (p[j].b - p[i].b) + p[i].a)
            inside = !inside;

        if (lathe && p[i].a == 0.0f && p[j].a == 0.0f)
            continue;

        float da = p[i].a - p[j].a, db = p[i].b - p[j].b;
        float len2 = da * da + db * db;

        if (len2 <= 0.0f)
            continue;

        float t = ((a - p[j].a) * da + (b - p[j].b) * db) / len2;
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;

        float qa = p[j].a + t * da, qb = p[j].b + t * db;
        float d2 = (a - qa) * (a - qa) + (b - qb) * (b - qb);

        if (d2 < best)
        {
            best = d2;
            ca = qa;
            cb = qb;
            // Edge normal; the profiles are listed counter-clockwise
            float len = sqrtf(len2);
            ea = db / len;
            eb = -da / len;
        }
    }

    float dist = sqrtf(best);

    if (dist > 0.0001f)
    {
        float sign = inside ? -1.0f : 1.0f;
        na = sign * (a - ca) / dist;
        nb = sign * (b - cb) / dist;
    }
    else
    {
        na = ea;
        nb = eb;
    }

    return inside ? -dist : dist;
}

// If the camera sphere overlaps the collider, returns true and the push vector
static bool Overlap(const Collider& c, Vec3 p, Vec3& push)
{
    // World -> local: undo translation, then tilt (around Z), then yaw
    float x = p.x - c.pos.x;
    float y = p.y - c.pos.y - c.pivotY;
    float z = p.z - c.pos.z;

    // 1. ‰›ﬂ œÊ—«‰ «·‹ yaw √Ê·« ·Õ Ï ‰‘ €· »„Õ«Ê— «·»Ì  «·„Õ·Ì…
    float cy = cosf(c.yaw * DEG), sy = sinf(c.yaw * DEG);
    float rx = cy * x - sy * z;
    float rz = sy * x + cy * z;

    // 2. ‰œÊ¯— ÕÊ· «·„›’·… (pivotY, pivotZ)
    float ct = cosf(c.tilt * DEG), st = sinf(c.tilt * DEG);
    float lx, ly, lz;

    if (c.pivotZ != 0.0f) {
        // œÊ—«‰ ÕÊ· „ÕÊ— X („À· „›’·… ﬁ»… RockHouse)
        float dz = rz - c.pivotZ;
        lx = rx;
        ly = ct * y - st * dz + c.pivotY;
        lz = st * y + ct * dz + c.pivotZ;
    }
    else {
        // œÊ—«‰ ÕÊ· „ÕÊ— Z (‰›” ”·Êﬂ «·’«—ÊŒ «·ﬁœÌ„  „«„« »œÊ‰  €ÌÌ—)
        lx = ct * rx - st * y;
        ly = st * rx + ct * y + c.pivotY;
        lz = rz;
    }


    float dist, nx, ny, nz, na, nb;

    if (c.shape == Collider::LATHE)
    {
        float r = sqrtf(lx * lx + lz * lz);
        dist = PolygonDistance(c.profile, true, r, ly, na, nb);

        float ux = r > 0.0001f ? lx / r : 1.0f;
        float uz = r > 0.0001f ? lz / r : 0.0f;
        nx = na * ux;
        ny = nb;
        nz = na * uz;
    }
    else
    {
        float d2 = PolygonDistance(c.profile, false, lx, ly, na, nb);
        float dw = fabsf(lz) - c.halfWidth;
        float side = lz < 0.0f ? -1.0f : 1.0f;

        if (d2 > 0.0f && dw > 0.0f)          // near an edge or corner
        {
            dist = sqrtf(d2 * d2 + dw * dw);
            nx = na * d2 / dist;
            ny = nb * d2 / dist;
            nz = side * dw / dist;
        }
        else if (d2 > dw)                    // nearest the polygon outline
        {
            dist = d2;
            nx = na; ny = nb; nz = 0.0f;
        }
        else                                 // nearest a flat side
        {
            dist = dw;
            nx = 0.0f; ny = 0.0f; nz = side;
        }
    }

    float depth = CAMERA_RADIUS - dist;

    if (depth <= 0.0f)
        return false;

    // Local -> world direction: undo tilt first, then undo yaw
    float wx, wy, wz;
    if (c.pivotZ != 0.0f) {
        // ⁄ﬂ” «·œÊ—«‰ ÕÊ· „ÕÊ— X („À· ﬁ»… RockHouse)
        wx = nx;
        wy = ct * ny + st * nz;
        wz = -st * ny + ct * nz;
    }
    else {
        // ⁄ﬂ” «·œÊ—«‰ ÕÊ· „ÕÊ— Z (‰›” ”·Êﬂ «·’«—ÊŒ «·ﬁœÌ„)
        wx = ct * nx + st * ny;
        wy = -st * nx + ct * ny;
        wz = nz;
    }

    push.x = (cy * wx + sy * wz) * depth;
    push.y = wy * depth;
    push.z = (-sy * wx + cy * wz) * depth;
    return true;

}

static void KeepOnSeaFloor(Vec3& p)
{
    const float limit = GROUND_HALF - CAMERA_RADIUS;

    if (p.y < MIN_EYE_HEIGHT) p.y = MIN_EYE_HEIGHT;
    if (p.x > limit) p.x = limit;
    if (p.x < -limit) p.x = -limit;
    if (p.z > limit) p.z = limit;
    if (p.z < -limit) p.z = -limit;
}

// Pushes p out of everything. Returns false if it is still squeezed.
static bool PushOut(Vec3& p, const std::vector<Collider>& colliders)
{
    KeepOnSeaFloor(p);

    for (int pass = 0; pass < 10; pass++)
    {
        bool touched = false;

        for (size_t i = 0; i < colliders.size(); i++)
        {
            Vec3 push;

            if (!Overlap(colliders[i], p, push))
                continue;

            // Ignore contact smaller than rounding error
            if (push.x * push.x + push.y * push.y + push.z * push.z < 1e-7f)
                continue;

            p.x += push.x * 1.001f;
            p.y += push.y * 1.001f;
            p.z += push.z * 1.001f;
            KeepOnSeaFloor(p);
            touched = true;
        }

        if (!touched)
            return true;
    }

    return false;
}

static float Length(float x, float y, float z)
{
    return sqrtf(x * x + y * y + z * z);
}

Vec3 CollisionWorld::resolve(Vec3 from, Vec3 to,
                             const std::vector<Collider>& colliders)
{
    // 1) Moving objects push the camera. Replay their movement in small steps,
    //    so a fast rocket cannot jump over it.
    float moved = 0.0f;
    bool sameList = previous.size() == colliders.size();

    for (size_t i = 0; sameList && i < colliders.size(); i++)
    {
        float d = Length(colliders[i].pos.x - previous[i].pos.x,
                         colliders[i].pos.y - previous[i].pos.y,
                         colliders[i].pos.z - previous[i].pos.z);
        if (d > moved) moved = d;
    }

    int steps = 1;

    if (sameList && moved > STEP && moved < MAX_SWEEP)
        steps = (int)(moved / STEP) + 1;

    Vec3 p = from;
    std::vector<Collider> between = colliders;

    for (int s = 1; s <= steps; s++)
    {
        float t = (float)s / steps;

        for (size_t i = 0; steps > 1 && i < colliders.size(); i++)
        {
            const Collider& a = previous[i];
            const Collider& b = colliders[i];
            between[i].pos.x = a.pos.x + (b.pos.x - a.pos.x) * t;
            between[i].pos.y = a.pos.y + (b.pos.y - a.pos.y) * t;
            between[i].pos.z = a.pos.z + (b.pos.z - a.pos.z) * t;
            between[i].tilt = a.tilt + (b.tilt - a.tilt) * t;
        }

        // Squeezed between two solids (or the rocket was reset on top of
        // the camera): try higher and higher until there is a free place
        if (!PushOut(p, between))
        {
            for (int k = 1; k <= 200; k++)
            {
                Vec3 higher = { p.x, p.y + 0.1f * k, p.z };

                if (PushOut(higher, between))
                {
                    p = higher;
                    break;
                }
            }
        }
    }

    previous = colliders;

    // 2) The player's own movement, in small steps. Pushing out along the
    //    surface normal keeps the sideways part, so the camera slides.
    float dx = to.x - from.x, dy = to.y - from.y, dz = to.z - from.z;
    int n = (int)(Length(dx, dy, dz) / STEP) + 1;

    for (int i = 0; i < n; i++)
    {
        Vec3 next = { p.x + dx / n, p.y + dy / n, p.z + dz / n };

        if (!PushOut(next, colliders))
            break;                        // no free place: stay here

        p = next;
    }

    return p;
}
