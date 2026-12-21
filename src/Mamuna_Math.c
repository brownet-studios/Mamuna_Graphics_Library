#include <Mamuna_Math.h>
#include <limits.h>
#include <float.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>

int mode = -1;

void glm_vec2(const float* __restrict v, vec2 dest){
	if(!v){
		dest[0] = dest[1] = 0.f;
		return;
	}
	dest[0] = v[0];
	dest[1] = v[1];
}

void glm_vec2_from_v3(const vec3 v, vec2 d){
	d[0] = v[0];
	d[1] = v[1];
}

void glm_vec2_from_v4(const vec4 v, vec2 d){
	d[0] = v[0];
	d[1] = v[1];
}

void glm_vec2_copy(const vec2 a, vec2 dest){
	dest[0] = a[0];
	dest[1] = a[1];
}

void glm_vec2_zero(vec2 v){
	v[0] = v[1] = 0.f;
}

void glm_vec2_one(vec2 v){
	v[0] = v[1] = 1.f;
}

float glm_vec2_dot(const vec2 a, const vec2 b){
	return (a[0] * b[0]) + (a[1] * b[1]);
}

float glm_vec2_cross(const vec2 a, const vec2 b){
	return (a[0] * b[1]) - (a[1] * b[0]);
}

float glm_vec2_len(const vec2 v){
	return sqrtf(glm_vec2_len2(v));
}

float glm_vec2_len2(const vec2 v){
	return glm_vec2_dot(v, v);
}

void glm_vec2_addto(const vec2 a, const vec2 b, vec2 d){
	d[0] = a[0] + b[0];
	d[1] = a[1] + b[1];
}

void glm_vec2_addsto(const vec2 a, const float s, vec2 d){
	d[0] = a[0] + s;
	d[1] = a[1] + s;
}

void glm_vec2_subto(const vec2 a, const vec2 b, vec2 d){
	d[0] = a[0] - b[0];
	d[1] = a[1] - b[1];
}

void glm_vec2_substo(const vec2 a, const float s, vec2 d){
	d[0] = a[0] - s;
	d[1] = a[1] - s;
}

void glm_vec2_multo(const vec2 a, const vec2 b, vec2 d){
	d[0] = a[0] * b[0];
	d[1] = a[1] * b[1];
}

void glm_vec2_scaleto(const vec2 a, const float s, vec2 d){
	d[0] = a[0] * s;
	d[1] = a[1] * s;
}

void glm_vec2_scaleto_as(const vec2 a, const float s, vec2 d){
	float norm = glm_vec2_len2(a);
	if(norm < (FLT_EPSILON * FLT_EPSILON)){
		glm_vec2_zero(d);
		return;
	}

	glm_vec2_scaleto(a, s / sqrtf(norm), d);
}

void glm_vec2_divto(const vec2 a, const vec2 b, vec2 d){
	d[0] = a[0] / b[0];
	d[1] = a[1] / b[1];
}

void glm_vec2_divsto(const vec2 a, const float s, vec2 d){
	d[0] = a[0] / s;
	d[1] = a[1] / s;
}

void glm_vec2_add(vec2 a, const vec2 b){
	a[0] += b[0];
	a[1] += b[1];
}

void glm_vec2_adds(vec2 a, const float s){
	a[0] += s;
	a[1] += s;
}

void glm_vec2_sub(vec2 a, const vec2 b){
	a[0] -= b[0];
	a[1] -= b[1];
}

void glm_vec2_subs(vec2 a, const float s){
	a[0] -= s;
	a[1] -= s;
}

void glm_vec2_mul(vec2 a, const vec2 b){
	a[0] *= b[0];
	a[1] *= b[1];
}

void glm_vec2_scale(vec2 a, const float s){
	a[0] *= s;
	a[1] *= s;
}


void glm_vec2_div(vec2 a, const vec2 b){
	a[0] /= b[0];
	a[1] /= b[1];
}

void glm_vec2_divs(vec2 a, const float s){
	a[0] /= s;
	a[1] /= s;
}

void glm_vec2_max(vec2 a, const vec2 b){
	a[0] = a[0] > b[0] ? a[0] : b[0];
	a[1] = a[1] > b[1] ? a[1] : b[1];
}

void glm_vec2_min(vec2 a, const vec2 b){
	a[0] = a[0] < b[0] ? a[0] : b[0];
	a[1] = a[1] < b[1] ? a[1] : b[1];
}

void glm_vec2_maxto(const vec2 a, const vec2 b, vec2 d){
	d[0] = a[0] > b[0] ? a[0] : b[0];
	d[1] = a[1] > b[1] ? a[1] : b[1];
}

void glm_vec2_minto(const vec2 a, const vec2 b, vec2 d){
	d[0] = a[0] < b[0] ? a[0] : b[0];
	d[1] = a[1] < b[1] ? a[1] : b[1];
}

void glm_vec2_neg(vec2 a){
	a[0] = -a[0];
	a[1] = -a[1];
}

void glm_vec2_negto(const vec2 a, vec2 d){
	d[0] = -a[0];
	d[1] = -a[1];
}

void glm_vec2_norm(vec2 v){
	float lensq = glm_vec2_len2(v);

	if(lensq < (FLT_EPSILON * FLT_EPSILON)){
		v[0] = v[1] = 0.f;
		return;
	}

	float len = sqrtf(lensq);
	glm_vec2_divs(v, len);
}

void glm_vec2_normto(const vec2 v, vec2 d){
	float lensq = glm_vec2_len2(v);
	if(lensq < (FLT_EPSILON * FLT_EPSILON)){
		glm_vec2_zero(d);
	}

	float len = sqrtf(lensq);
	glm_vec2_divsto(v, len, d);
}

void glm_vec2_rotate(const vec2 v, float angle, vec2 d){
	float c, s;
	c = cosf(angle);
	s = sinf(angle);

	d[0] = v[0] * c - v[1] * s;
	d[1] = v[0] * s + v[1] * c;
}

float glm_vec2_dist2(const vec2 a, const vec2 b){
	return ((b[0] - a[0]) * (b[0] - a[0])) + ((b[1] - a[1]) * (b[1] - a[1]));
}

float glm_vec2_dist(const vec2 a, const vec2 b){
	return sqrtf(glm_vec2_dist2(a, b));
}

void glm_vec2_center(const vec2 a, const vec2 b, vec2 d){
	glm_vec2_addto(a, b, d);
	glm_vec2_scaleto(d, .5f, d);
}

void glm_vec2_clamp(vec2 v, const float min, const float max){
	v[0] = v[0] < min ? min : v[0] > max ? max : v[0];
	v[1] = v[1] < min ? min : v[1] > max ? max : v[1];
}

void glm_vec2_clampto(const vec2 v, const float min, const float max, vec2 d){
	d[0] = v[0] < min ? min : v[0] > max ? max : v[0];
	d[1] = v[1] < min ? min : v[1] > max ? max : v[1];
}

void glm_vec2_lerp(const vec2 a, const vec2 b, float t, vec2 d){
	t = t < 0.f ? 0.f : t > 1.f ? 1.f : t;

	d[0] = a[0] + t * (b[0] - a[0]);
	d[1] = a[1] + t * (b[1] - a[1]);
}

void glm_vec2_reflect(const vec2 a, const vec2 n, vec2 d){
	float dot = glm_vec2_dot(a, n) * 2;
	d[0] = a[0] - dot * n[0];
	d[1] = a[1] - dot * n[1];
}

bool glm_vec2_refract(const vec2 a, const vec2 n, float eta, vec2 d){
	float ndi = glm_vec2_dot(n, a);
	float c = eta * ndi;
	float k = 1.f - eta * eta + c * c;
	if(k < 0.f){
		glm_vec2_zero(d);
		return false;
	}
	float t = -c - sqrtf(k);
	d[0] = eta * a[0] + t * n[0];
	d[1] = eta * a[1] + t * n[1];
	return true;
}

void glm_vec2_fill(vec2 v, const float s){
	v[0] = v[1] = s;
}

void glm_vec3(const float* __restrict v, vec3 dest){
	if(!v) {
		dest[0] = dest[1] = dest[2] = 0.f;
		return;
	}

	dest[0] = v[0];
	dest[1] = v[1];
	dest[2] = v[2];
}

void glm_vec3_fill(vec3 d, const float s){
	d[0] = d[1] = d[2] = s;
}

void glm_vec3_from_v4(const vec4 v, vec3 d){
	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
}

void glm_vec3_from_v2(const vec2 v, float last, vec3 d){
	d[0] = v[0];
	d[1] = v[1];
	d[2] = last;
}

void glm_vec3_copy(const vec3 v, vec3 d){
	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
}

void glm_vec3_zero(vec3 v){
	v[0] = v[1] = v[2] = 0.f;
}

void glm_vec3_one(vec3 v){
	v[0] = v[1] = v[2] = 1.f;
}

float glm_vec3_dot(const vec3 a, const vec3 b){
	return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

void glm_vec3_cross(const vec3 a, const vec3 b, vec3 d){
	d[0] = a[1] * b[2] - a[2] * b[1];
	d[1] = a[0] * b[2] - a[2] * b[0];
	d[2] = a[0] * b[1] - a[1] * b[0];
}

float glm_vec3_len2(const vec3 v){
	return glm_vec3_dot(v, v);
}

float glm_vec3_len(const vec3 v){
	return sqrtf(glm_vec3_len2(v));
}

void glm_vec3_addto(const vec3 a, const vec3 b, vec3 d){
	d[0] = a[0] + b[0];
	d[1] = a[1] + b[1];
	d[2] = a[2] + b[2];
}

void glm_vec3_addsto(const vec3 a, const float s, vec3 d){
	d[0] = a[0] + s;
	d[1] = a[1] + s;
	d[2] = a[2] + s;
}

void glm_vec3_subto(const vec3 a, const vec3 b, vec3 d){
	d[0] = a[0] - b[0];
	d[1] = a[1] - b[1];
	d[2] = a[2] - b[2];
}

void glm_vec3_substo(const vec3 v, const float s, vec3 d){
	d[0] = v[0] + s;
	d[1] = v[1] + s;
	d[2] = v[2] + s;
}

void glm_vec3_multo(const vec3 a, const vec3 b, vec3 d){
	d[0] = a[0] * b[0];
	d[1] = a[1] * b[1];
	d[2] = a[2] * b[2];
}

void glm_vec3_scaleto(const vec3 v, const float s, vec3 d){
	d[0] = v[0] * s;
	d[1] = v[1] * s;
	d[2] = v[2] * s;
}

void glm_vec3_scaleto_as(const vec3 v, const float s, vec3 d){
	float lensq = glm_vec3_len2(v);
	if(lensq < FLT_EPSILON * FLT_EPSILON){
		glm_vec3_zero(d);
		return;
	}
	glm_vec3_scaleto(v, s / sqrtf(lensq), d);
}

void glm_vec3_divto(const vec3 a, const vec3 b, vec3 d){
	d[0] = a[0] / b[0];
	d[1] = a[1] / b[1];
	d[2] = a[2] / b[2];
}

void glm_vec3_divsto(const vec3 v, const float s, vec3 d){
	d[0] = v[0] / s;
	d[1] = v[1] / s;
	d[2] = v[2] / s;
}

void glm_vec3_add(vec3 a, const vec3 b){
	a[0] += b[0];
	a[1] += b[1];
	a[2] += b[2];
}

void glm_vec3_adds(vec3 a, const float s){
	a[0] += s;
	a[1] += s;
	a[2] += s;
}


void glm_vec3_sub(vec3 a, const vec3 b){
	a[0] -= b[0];
	a[1] -= b[1];
	a[2] -= b[2];
}

void glm_vec3_subs(vec3 a, const float s){
	a[0] -= s;
	a[1] -= s;
	a[2] -= s;
}

void glm_vec3_mul(vec3 a, const vec3 b){
	a[0] *= b[0];
	a[1] *= b[1];
	a[2] *= b[2];
}

void glm_vec3_scale(vec3 a, const float s){
	a[0] *= s;
	a[1] *= s;
	a[2] *= s;
}

void glm_vec3_div(vec3 a, const vec3 b){
	a[0] /= b[0];
	a[1] /= b[1];
	a[2] /= b[2];
}

void glm_vec3_divs(vec3 a, const float s){
	a[0] /= s;
	a[1] /= s;
	a[2] /= s;
}

void glm_vec3_max(vec3 a, const vec3 b){
	a[0] = a[0] > b[0] ? a[0] : b[0];
	a[1] = a[1] > b[1] ? a[1] : b[1];
	a[2] = a[2] > b[2] ? a[2] : b[2];
}

void glm_vec3_min(vec3 a, const vec3 b){
	a[0] = a[0] < b[0] ? a[0] : b[0];
	a[1] = a[1] < b[1] ? a[1] : b[1];
	a[2] = a[2] < b[2] ? a[2] : b[2];
}


void glm_vec3_maxto(const vec3 a, const vec3 b, vec3 d){
	d[0] = a[0] > b[0] ? a[0] : b[0];
	d[1] = a[1] > b[1] ? a[1] : b[1];
	d[2] = a[2] > b[2] ? a[2] : b[2];
}

void glm_vec3_minto(const vec3 a, const vec3 b, vec3 d){
	d[0] = a[0] < b[0] ? a[0] : b[0];
	d[1] = a[1] < b[1] ? a[1] : b[1];
	d[2] = a[2] < b[2] ? a[2] : b[2];
}

void glm_vec3_neg(vec3 v){
	v[0] = -v[0];
	v[1] = -v[1];
	v[2] = -v[2];
}

void glm_vec3_negto(const vec3 v, vec3 d){
	d[0] = -v[0];
	d[1] = -v[1];
	d[2] = -v[2];
}

void glm_vec3_norm(vec3 d){
	float lensq = glm_vec3_len2(d);

	if(lensq < (FLT_EPSILON * FLT_EPSILON)){
		return;
	}
	glm_vec3_divs(d, sqrtf(lensq));
}

void glm_vec3_normto(const vec3 a, vec3 d){
	glm_vec3_copy(a, d);
	glm_vec3_norm(d);
}

float glm_vec3_angle(const vec3 a, const vec3 b){
	float lensq1 = glm_vec3_len2(a);
	float lensq2 = glm_vec3_len2(b);

	if(lensq1 < (FLT_EPSILON * FLT_EPSILON) ||
			lensq2 < (FLT_EPSILON * FLT_EPSILON)){
		return 0.f;
	}


	float norm = 1.f / (sqrtf(lensq1) * sqrtf(lensq2));
	float dot = glm_vec3_dot(a, b) * norm;


	if(dot > 1.f){
		return 0.f;
	} else if(dot < -1.f){
		return M_PI;
	}


	return acosf(dot);
}

void glm_vec3_rotate(vec3 v, float angle, const vec3 axis){
	float lensq = glm_vec3_len2(axis);

	if(lensq < (FLT_EPSILON * FLT_EPSILON)){
		return;
	}

	vec3 k, crossAxis;
	glm_vec3_normto(axis, k);

	glm_vec3_cross(k, v, crossAxis);
	float dotAxis = glm_vec3_dot(k, v);
	float c = cosf(angle);
	float s = sinf(angle);
	float t = dotAxis * (1.f - c);
	v[0] = v[0] * c + crossAxis[0] * s + k[0] * t;
	v[1] = v[1] * c + crossAxis[1] * s + k[1] * t;
	v[2] = v[2] * c + crossAxis[2] * s + k[2] * t;
}

void glm_vec3_proj(const vec3 a, const vec3 b, vec3 d){
	float lensq = glm_vec3_len2(b);

	if(lensq < (FLT_EPSILON * FLT_EPSILON)){
		glm_vec3_zero(d);
		return;
	}

	float dot = glm_vec3_dot(a, b) / lensq;
	d[0] = dot * b[0];
	d[1] = dot * b[1];
	d[2] = dot * b[2];
}

void glm_vec3_center(const vec3 a, const vec3 b, vec3 d){
	glm_vec3_addto(a, b, d);
	glm_vec3_scaleto(d, .5f, d);
}

float glm_vec3_dist2(const vec3 a, const vec3 b){
	vec3 d;
	glm_vec3_subto(b, a, d);
	return glm_vec3_len2(d);
}

float glm_vec3_dist(const vec3 a, const vec3 b){
	return sqrtf(glm_vec3_dist2(a, b));
}

void glm_vec3_ortho(const vec3 v, vec3 d){
	float ign;
	float modto = modff(fabsf(v[0]) + .5f, &ign);
	d[0] = -v[1];
	d[1] = v[0] - modto * v[2];
	d[2] = modto * v[1];
}

void glm_vec3_clamp(vec3 d, float min, float max){
	d[0] = d[0] > max ? max : d[0] < min ? min : d[0];
	d[1] = d[1] > max ? max : d[1] < min ? min : d[1];
	d[2] = d[2] > max ? max : d[2] < min ? min : d[2];
}

void glm_vec3_clampto(const vec3 v, float min, float max, vec3 d){
	d[0] = v[0] > max ? max : v[0] < min ? min : v[0];
	d[1] = v[1] > max ? max : v[1] < min ? min : v[1];
	d[2] = v[2] > max ? max : v[2] < min ? min : v[2];
}

void glm_vec3_lerp(const vec3 a, const vec3 b, float t, vec3 d){
	t = t > 1.f ? 1.f : t < 0.f ? 0.f : t;

	d[0] = a[0] + t * (b[0] - a[0]);
	d[1] = a[1] + t * (b[1] - a[1]);
	d[2] = a[2] + t * (b[2] - a[2]);
}

void glm_vec3_faceforward(const vec3 a, const vec3 b,
	 const vec3 ref, vec3 d){
	if(glm_vec3_dot(b, ref) < 0.f){
		glm_vec3_copy(a, d);
	} else {
		glm_vec3_negto(a, d);
	}
}

void glm_vec3_reflect(const vec3 a, const vec3 n, vec3 d){
	float dot = glm_vec3_dot(a, n) * 2;
	d[0] = a[0] - dot * n[0];
	d[1] = a[1] - dot * n[1];
	d[2] = a[2] - dot * n[2];
}

bool glm_vec3_refract(const vec3 a, const vec3 n, float eta, vec3 d){
	float ndi = glm_vec3_dot(n, a);
	float c = eta * ndi;
	float k = 1.f - eta * eta + c * c;
	if(k < 0.f){
		glm_vec3_zero(d);
		return false;
	}
	float t = -c - sqrtf(k);
	d[0] = eta * a[0] + t * n[0];
	d[1] = eta * a[1] + t * n[1];
	d[2] = eta * a[2] + t * n[2];
	return true;
}

void glm_vec4(const float* __restrict v, vec4 d){
	if(!v){
		d[0] = d[1] = d[2] = d[3] = 0.f;
		return;
	}
	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
	d[3] = v[3];
}

void glm_vec4_fill(vec4 d, const float s){
	d[0] = d[1] = d[2] = d[3] = s;
}

void glm_vec4_from_v3(const vec3 v, const float last, vec4 d){
	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
	d[3] = last;
}

void glm_vec4_copy(const vec4 a, vec4 d){
	d[0] = a[0];
	d[1] = a[1];
	d[2] = a[2];
	d[3] = a[3];
}

void glm_vec4_zero(vec4 d){
	d[0] = d[1] = d[2] = d[3] = 0.f;
}

void glm_vec4_one(vec4 d){
	d[0] = d[1] = d[2] = d[3] = 1.f;
}

float glm_vec4_dot(const vec4 a, const vec4 b){
	return (a[0] * b[0]) + (a[1] * b[1]) +
		(a[2] * b[2]) + (a[3] * b[3]);
}

float glm_vec4_len2(const vec4 a){
	return glm_vec4_dot(a, a);
}

float glm_vec4_len(const vec4 a){
	return sqrtf(glm_vec4_len2(a));
}

void glm_vec4_addto(const vec4 a, const vec4 b, vec4 d){
	d[0] = a[0] + b[0];
	d[1] = a[1] + b[1];
	d[2] = a[2] + b[2];
	d[3] = a[3] + b[3];
}

void glm_vec4_addsto(const vec4 a, const float s, vec4 d){
	d[0] = a[0] + s;
	d[1] = a[1] + s;
	d[2] = a[2] + s;
	d[3] = a[3] + s;
}

void glm_vec4_subto(const vec4 a, const vec4 b, vec4 d){
	d[0] = a[0] - b[0];
	d[1] = a[1] - b[1];
	d[2] = a[2] - b[2];
	d[3] = a[3] - b[3];
}

void glm_vec4_substo(const vec4 a, const float s, vec4 d){
	d[0] = a[0] - s;
	d[1] = a[1] - s;
	d[2] = a[2] - s;
	d[3] = a[3] - s;
}

void glm_vec4_multo(const vec4 a, const vec4 b, vec4 d){
	d[0] = a[0] * b[0];
	d[1] = a[1] * b[1];
	d[2] = a[2] * b[2];
	d[3] = a[3] * b[3];
}

void glm_vec4_scaleto(const vec4 a, const float s, vec4 d){
	d[0] = a[0] * s;
	d[1] = a[1] * s;
	d[2] = a[2] * s;
	d[3] = a[3] * s;
}

void glm_vec4_scaleto_as(const vec4 a, const float s, vec4 d){
	float lensq = glm_vec4_len2(a);
	if(lensq < (FLT_EPSILON * FLT_EPSILON)){
		glm_vec4_zero(d);
		return;
	}
	glm_vec4_scaleto(a, s / sqrtf(lensq), d);
}

void glm_vec4_divto(const vec4 a, const vec4 b, vec4 d){
	d[0] = a[0] / b[0];
	d[1] = a[1] / b[1];
	d[2] = a[2] / b[2];
	d[3] = a[3] / b[3];
}

void glm_vec4_divsto(const vec4 a, const float s, vec4 d){
	d[0] = a[0] / s;
	d[1] = a[1] / s;
	d[2] = a[2] / s;
	d[3] = a[3] / s;
}

void glm_vec4_add(vec4 a, const vec4 b){
	a[0] += b[0];
	a[1] += b[1];
	a[2] += b[2];
	a[3] += b[3];
}

void glm_vec4_adds(vec4 a, const float s){
	a[0] += s;
	a[1] += s;
	a[2] += s;
	a[3] += s;
}


void glm_vec4_sub(vec4 a, const vec4 b){
	a[0] -= b[0];
	a[1] -= b[1];
	a[2] -= b[2];
	a[3] -= b[3];
}

void glm_vec4_subs(vec4 a, const float s){
	a[0] -= s;
	a[1] -= s;
	a[2] -= s;
	a[3] -= s;
}


void glm_vec4_mul(vec4 a, const vec4 b){
	a[0] *= b[0];
	a[1] *= b[1];
	a[2] *= b[2];
	a[3] *= b[3];
}

void glm_vec4_scale(vec4 a, const float s){
	a[0] *= s;
	a[1] *= s;
	a[2] *= s;
	a[3] *= s;
}

void glm_vec4_div(vec4 a, const vec4 b){
	a[0] /= b[0];
	a[1] /= b[1];
	a[2] /= b[2];
	a[3] /= b[3];
}

void glm_vec4_divs(vec4 a, const float s){
	a[0] /= s;
	a[1] /= s;
	a[2] /= s;
	a[3] /= s;
}

void glm_vec4_max(vec4 a, const vec4 b){
	a[0] = a[0] > b[0] ? a[0] : b[0];
	a[1] = a[1] > b[1] ? a[1] : b[1];
	a[2] = a[2] > b[2] ? a[2] : b[2];
	a[3] = a[3] > b[3] ? a[3] : b[3];
}

void glm_vec4_min(vec4 a, const vec4 b){
	a[0] = a[0] < b[0] ? a[0] : b[0];
	a[1] = a[1] < b[1] ? a[1] : b[1];
	a[2] = a[2] < b[2] ? a[2] : b[2];
	a[3] = a[3] < b[3] ? a[3] : b[3];
}

void glm_vec4_maxto(const vec4 a, const vec4 b, vec4 d){
	d[0] = a[0] > b[0] ? a[0] : b[0];
	d[1] = a[1] > b[1] ? a[1] : b[1];
	d[2] = a[2] > b[2] ? a[2] : b[2];
	d[3] = a[3] > b[3] ? a[3] : b[3];
}

void glm_vec4_minto(const vec4 a, const vec4 b, vec4 d){
	d[0] = a[0] < b[0] ? a[0] : b[0];
	d[1] = a[1] < b[1] ? a[1] : b[1];
	d[2] = a[2] < b[2] ? a[2] : b[2];
	d[3] = a[3] < b[3] ? a[3] : b[3];
}

void glm_vec4_neg(vec4 v){
	v[0] = -v[0];
	v[1] = -v[1];
	v[2] = -v[2];
	v[3] = -v[3];
}

void glm_vec4_negto(const vec4 v, vec4 d){
	d[0] = -v[0];
	d[1] = -v[1];
	d[2] = -v[2];
	d[3] = -v[3];
}

void glm_vec4_norm(vec4 v){
	float lensq = glm_vec4_len2(v);
	if(lensq < (FLT_EPSILON * FLT_EPSILON)){
		glm_vec4_zero(v);
		return;
	}
	float len = sqrtf(lensq);
	glm_vec4_divs(v, len);
}

void glm_vec4_normto(const vec4 v, vec4 d){
	glm_vec4_copy(v, d);
	glm_vec4_norm(d);
}

float glm_vec4_dist2(const vec4 a, const vec4 b){
	vec4 d;
	glm_vec4_subto(a, b, d);
	return glm_vec4_len2(d);
}

float glm_vec4_dist(const vec4 a, const vec4 b){
	float dist2 = glm_vec4_dist2(a, b);
	if(dist2 < (FLT_EPSILON * FLT_EPSILON)){
		return 0.f;
	}

	return sqrtf(dist2);
}

void glm_vec4_clamp(vec4 v, const float min, const float max){
	v[0] = v[0] > max ? max : v[0] < min ? min : v[0];
	v[1] = v[1] > max ? max : v[1] < min ? min : v[1];
	v[2] = v[2] > max ? max : v[2] < min ? min : v[2];
	v[3] = v[3] > max ? max : v[3] < min ? min : v[3];
}

void glm_vec4_clampto(const vec4 v, const float min, const float max, vec4 d){
	d[0] = v[0] > max ? max : v[0] < min ? min : v[0];
	d[1] = v[1] > max ? max : v[1] < min ? min : v[1];
	d[2] = v[2] > max ? max : v[2] < min ? min : v[2];
	d[3] = v[3] > max ? max : v[3] < min ? min : v[3];
}

void glm_vec4_lerp(const vec4 a, const vec4 b, float t, vec4 d){
	t = t > 1.f ? 1.f : t < 0.f ? 0.f : t;

	d[0] = a[0] + t * (b[0] - a[0]);
	d[1] = a[1] + t * (b[1] - a[1]);
	d[2] = a[2] + t * (b[2] - a[2]);
	d[3] = a[3] + t * (b[3] - a[3]);
}

void glm_vec4_cubic(const float s, vec4 d){
	float ss = s*s;

	d[0] = ss * s;
	d[1] = ss;
	d[2] = s;
	d[3] = 1.f;
}

void glm_vec4_reflect(const vec4 a, const vec4 n, vec4 d){
	float dot = glm_vec4_dot(a, n) * 2;
	d[0] = a[0] - dot * n[0];
	d[1] = a[1] - dot * n[1];
	d[2] = a[2] - dot * n[2];
	d[3] = a[3] - dot * n[3];
}

bool glm_vec4_refract(const vec4 a, const vec4 n, const float eta, vec4 d){
	float ndi = glm_vec4_dot(n, a);
	float c = eta * ndi;
	float k = 1.f - eta * eta + c * c;
	if(k < 0.f){
		glm_vec4_zero(d);
		return false;
	}
	float t = -c - sqrtf(k);
	d[0] = eta * a[0] + t * n[0];
	d[1] = eta * a[1] + t * n[1];
	d[2] = eta * a[2] + t * n[2];
	d[3] = eta * a[3] + t * n[3];
	return true;

}

void glm_dvec2(const double* __restrict v, dvec2 dest){
	if(!v){
		dest[0] = dest[1] = 0.0;
		return;
	}
	dest[0] = v[0];
	dest[1] = v[1];
}

void glm_dvec2_from_v3(const dvec3 v, dvec2 d){
	d[0] = v[0];
	d[1] = v[1];
}

void glm_dvec2_from_v4(const dvec4 v, dvec2 d){
	d[0] = v[0];
	d[1] = v[1];
}

void glm_dvec2_copy(const dvec2 a, dvec2 dest){
	dest[0] = a[0];
	dest[1] = a[1];
}

void glm_dvec2_zero(dvec2 v){
	v[0] = v[1] = 0.0;
}

void glm_dvec2_one(dvec2 v){
	v[0] = v[1] = 1.0;
}

double glm_dvec2_dot(const dvec2 a, const dvec2 b){
	return (a[0] * b[0]) + (a[1] * b[1]);
}

double glm_dvec2_cross(const dvec2 a, const dvec2 b){
	return (a[0] * b[1]) - (a[1] * b[0]);
}

double glm_dvec2_len(const dvec2 v){
	return sqrt(glm_dvec2_len2(v));
}

double glm_dvec2_len2(const dvec2 v){
	return glm_dvec2_dot(v, v);
}

void glm_dvec2_addto(const dvec2 a, const dvec2 b, dvec2 d){
	d[0] = a[0] + b[0];
	d[1] = a[1] + b[1];
}

void glm_dvec2_addsto(const dvec2 a, const double s, dvec2 d){
	d[0] = a[0] + s;
	d[1] = a[1] + s;
}

void glm_dvec2_subto(const dvec2 a, const dvec2 b, dvec2 d){
	d[0] = a[0] - b[0];
	d[1] = a[1] - b[1];
}

void glm_dvec2_substo(const dvec2 a, const double s, dvec2 d){
	d[0] = a[0] - s;
	d[1] = a[1] - s;
}

void glm_dvec2_multo(const dvec2 a, const dvec2 b, dvec2 d){
	d[0] = a[0] * b[0];
	d[1] = a[1] * b[1];
}

void glm_dvec2_scaleto(const dvec2 a, const double s, dvec2 d){
	d[0] = a[0] * s;
	d[1] = a[1] * s;
}

void glm_dvec2_scaleto_as(const dvec2 a, const double s, dvec2 d){
	double norm = glm_dvec2_len2(a);
	if(norm < (DBL_EPSILON * DBL_EPSILON)){
		glm_dvec2_zero(d);
		return;
	}

	glm_dvec2_scaleto(a, s / sqrt(norm), d);
}

void glm_dvec2_divto(const dvec2 a, const dvec2 b, dvec2 d){
	d[0] = a[0] / b[0];
	d[1] = a[1] / b[1];
}

void glm_dvec2_divsto(const dvec2 a, const double s, dvec2 d){
	d[0] = a[0] / s;
	d[1] = a[1] / s;
}

void glm_dvec2_add(dvec2 a, const dvec2 b){
	a[0] += b[0];
	a[1] += b[1];
}

void glm_dvec2_adds(dvec2 a, const double s){
	a[0] += s;
	a[1] += s;
}

void glm_dvec2_sub(dvec2 a, const dvec2 b){
	a[0] -= b[0];
	a[1] -= b[1];
}

void glm_dvec2_subs(dvec2 a, const double s){
	a[0] -= s;
	a[1] -= s;
}

void glm_dvec2_mul(dvec2 a, const dvec2 b){
	a[0] *= b[0];
	a[1] *= b[1];
}

void glm_dvec2_scale(dvec2 a, const double s){
	a[0] *= s;
	a[1] *= s;
}


void glm_dvec2_div(dvec2 a, const dvec2 b){
	a[0] /= b[0];
	a[1] /= b[1];
}

void glm_dvec2_divs(dvec2 a, const double s){
	a[0] /= s;
	a[1] /= s;
}

void glm_dvec2_max(dvec2 a, const dvec2 b){
	a[0] = a[0] > b[0] ? a[0] : b[0];
	a[1] = a[1] > b[1] ? a[1] : b[1];
}

void glm_dvec2_min(dvec2 a, const dvec2 b){
	a[0] = a[0] < b[0] ? a[0] : b[0];
	a[1] = a[1] < b[1] ? a[1] : b[1];
}

void glm_dvec2_maxto(const dvec2 a, const dvec2 b, dvec2 d){
	d[0] = a[0] > b[0] ? a[0] : b[0];
	d[1] = a[1] > b[1] ? a[1] : b[1];
}

void glm_dvec2_minto(const dvec2 a, const dvec2 b, dvec2 d){
	d[0] = a[0] < b[0] ? a[0] : b[0];
	d[1] = a[1] < b[1] ? a[1] : b[1];
}

void glm_dvec2_neg(dvec2 a){
	a[0] = -a[0];
	a[1] = -a[1];
}

void glm_dvec2_negto(const dvec2 a, dvec2 d){
	d[0] = -a[0];
	d[1] = -a[1];
}

void glm_dvec2_norm(dvec2 v){
	double lensq = glm_dvec2_len2(v);

	if(lensq < (DBL_EPSILON * DBL_EPSILON)){
		v[0] = v[1] = 0.0;
		return;
	}

	double len = sqrt(lensq);
	glm_dvec2_divs(v, len);
}

void glm_dvec2_normto(const dvec2 v, dvec2 d){
	double lensq = glm_dvec2_len2(v);
	if(lensq < (DBL_EPSILON * DBL_EPSILON)){
		glm_dvec2_zero(d);
	}

	double len = sqrt(lensq);
	glm_dvec2_divsto(v, len, d);
}

void glm_dvec2_rotate(const dvec2 v, double angle, dvec2 d){
	double c, s;
	c = cos(angle);
	s = sin(angle);

	d[0] = v[0] * c - v[1] * s;
	d[1] = v[0] * s + v[1] * c;
}

double glm_dvec2_dist2(const dvec2 a, const dvec2 b){
	return ((b[0] - a[0]) * (b[0] - a[0])) + ((b[1] - a[1]) * (b[1] - a[1]));
}

double glm_dvec2_dist(const dvec2 a, const dvec2 b){
	return sqrt(glm_dvec2_dist2(a, b));
}

void glm_dvec2_center(const dvec2 a, const dvec2 b, dvec2 d){
	glm_dvec2_addto(a, b, d);
	glm_dvec2_scaleto(d, .5f, d);
}

void glm_dvec2_clamp(dvec2 v, const double min, const double max){
	v[0] = v[0] < min ? min : v[0] > max ? max : v[0];
	v[1] = v[1] < min ? min : v[1] > max ? max : v[1];
}

void glm_dvec2_clampto(const dvec2 v, const double min, const double max, dvec2 d){
	d[0] = v[0] < min ? min : v[0] > max ? max : v[0];
	d[1] = v[1] < min ? min : v[1] > max ? max : v[1];
}

void glm_dvec2_lerp(const dvec2 a, const dvec2 b, double t, dvec2 d){
	t = t < 0.0 ? 0.0 : t > 1.0 ? 1.0 : t;

	d[0] = a[0] + t * (b[0] - a[0]);
	d[1] = a[1] + t * (b[1] - a[1]);
}

void glm_dvec2_reflect(const dvec2 a, const dvec2 n, dvec2 d){
	double dot = glm_dvec2_dot(a, n) * 2;
	d[0] = a[0] - dot * n[0];
	d[1] = a[1] - dot * n[1];
}

bool glm_dvec2_refract(const dvec2 a, const dvec2 n, double eta, dvec2 d){
	double ndi = glm_dvec2_dot(n, a);
	double c = eta * ndi;
	double k = 1.0 - eta * eta + c * c;
	if(k < 0.0){
		glm_dvec2_zero(d);
		return false;
	}
	double t = -c - sqrt(k);
	d[0] = eta * a[0] + t * n[0];
	d[1] = eta * a[1] + t * n[1];
	return true;
}

void glm_dvec2_fill(dvec2 v, const double s){
	v[0] = v[1] = s;
}

void glm_dvec3(const double* __restrict v, dvec3 dest){
	if(!v) {
		dest[0] = dest[1] = dest[2] = 0.0;
		return;
	}

	dest[0] = v[0];
	dest[1] = v[1];
	dest[2] = v[2];
}

void glm_dvec3_fill(dvec3 d, const double s){
	d[0] = d[1] = d[2] = s;
}

void glm_dvec3_from_v4(const dvec4 v, dvec3 d){
	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
}

void glm_dvec3_from_v2(const dvec2 v, double last, dvec3 d){
	d[0] = v[0];
	d[1] = v[1];
	d[2] = last;
}

void glm_dvec3_copy(const dvec3 v, dvec3 d){
	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
}

void glm_dvec3_zero(dvec3 v){
	v[0] = v[1] = v[2] = 0.0;
}

void glm_dvec3_one(dvec3 v){
	v[0] = v[1] = v[2] = 1.0;
}

double glm_dvec3_dot(const dvec3 a, const dvec3 b){
	return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

void glm_dvec3_cross(const dvec3 a, const dvec3 b, dvec3 d){
	d[0] = a[1] * b[2] - a[2] * b[1];
	d[1] = a[0] * b[2] - a[2] * b[0];
	d[2] = a[0] * b[1] - a[1] * b[0];
}

double glm_dvec3_len2(const dvec3 v){
	return glm_dvec3_dot(v, v);
}

double glm_dvec3_len(const dvec3 v){
	return sqrt(glm_dvec3_len2(v));
}

void glm_dvec3_addto(const dvec3 a, const dvec3 b, dvec3 d){
	d[0] = a[0] + b[0];
	d[1] = a[1] + b[1];
	d[2] = a[2] + b[2];
}

void glm_dvec3_addsto(const dvec3 a, const double s, dvec3 d){
	d[0] = a[0] + s;
	d[1] = a[1] + s;
	d[2] = a[2] + s;
}

void glm_dvec3_subto(const dvec3 a, const dvec3 b, dvec3 d){
	d[0] = a[0] - b[0];
	d[1] = a[1] - b[1];
	d[2] = a[2] - b[2];
}

void glm_dvec3_substo(const dvec3 v, const double s, dvec3 d){
	d[0] = v[0] + s;
	d[1] = v[1] + s;
	d[2] = v[2] + s;
}

void glm_dvec3_multo(const dvec3 a, const dvec3 b, dvec3 d){
	d[0] = a[0] * b[0];
	d[1] = a[1] * b[1];
	d[2] = a[2] * b[2];
}

void glm_dvec3_scaleto(const dvec3 v, const double s, dvec3 d){
	d[0] = v[0] * s;
	d[1] = v[1] * s;
	d[2] = v[2] * s;
}

void glm_dvec3_scaleto_as(const dvec3 v, const double s, dvec3 d){
	double lensq = glm_dvec3_len2(v);
	if(lensq < DBL_EPSILON * DBL_EPSILON){
		glm_dvec3_zero(d);
		return;
	}
	glm_dvec3_scaleto(v, s / sqrt(lensq), d);
}

void glm_dvec3_divto(const dvec3 a, const dvec3 b, dvec3 d){
	d[0] = a[0] / b[0];
	d[1] = a[1] / b[1];
	d[2] = a[2] / b[2];
}

void glm_dvec3_divsto(const dvec3 v, const double s, dvec3 d){
	d[0] = v[0] / s;
	d[1] = v[1] / s;
	d[2] = v[2] / s;
}

void glm_dvec3_add(dvec3 a, const dvec3 b){
	a[0] += b[0];
	a[1] += b[1];
	a[2] += b[2];
}

void glm_dvec3_adds(dvec3 a, const double s){
	a[0] += s;
	a[1] += s;
	a[2] += s;
}


void glm_dvec3_sub(dvec3 a, const dvec3 b){
	a[0] -= b[0];
	a[1] -= b[1];
	a[2] -= b[2];
}

void glm_dvec3_subs(dvec3 a, const double s){
	a[0] -= s;
	a[1] -= s;
	a[2] -= s;
}

void glm_dvec3_mul(dvec3 a, const dvec3 b){
	a[0] *= b[0];
	a[1] *= b[1];
	a[2] *= b[2];
}

void glm_dvec3_scale(dvec3 a, const double s){
	a[0] *= s;
	a[1] *= s;
	a[2] *= s;
}

void glm_dvec3_div(dvec3 a, const dvec3 b){
	a[0] /= b[0];
	a[1] /= b[1];
	a[2] /= b[2];
}

void glm_dvec3_divs(dvec3 a, const double s){
	a[0] /= s;
	a[1] /= s;
	a[2] /= s;
}

void glm_dvec3_max(dvec3 a, const dvec3 b){
	a[0] = a[0] > b[0] ? a[0] : b[0];
	a[1] = a[1] > b[1] ? a[1] : b[1];
	a[2] = a[2] > b[2] ? a[2] : b[2];
}

void glm_dvec3_min(dvec3 a, const dvec3 b){
	a[0] = a[0] < b[0] ? a[0] : b[0];
	a[1] = a[1] < b[1] ? a[1] : b[1];
	a[2] = a[2] < b[2] ? a[2] : b[2];
}


void glm_dvec3_maxto(const dvec3 a, const dvec3 b, dvec3 d){
	d[0] = a[0] > b[0] ? a[0] : b[0];
	d[1] = a[1] > b[1] ? a[1] : b[1];
	d[2] = a[2] > b[2] ? a[2] : b[2];
}

void glm_dvec3_minto(const dvec3 a, const dvec3 b, dvec3 d){
	d[0] = a[0] < b[0] ? a[0] : b[0];
	d[1] = a[1] < b[1] ? a[1] : b[1];
	d[2] = a[2] < b[2] ? a[2] : b[2];
}

void glm_dvec3_neg(dvec3 v){
	v[0] = -v[0];
	v[1] = -v[1];
	v[2] = -v[2];
}

void glm_dvec3_negto(const dvec3 v, dvec3 d){
	d[0] = -v[0];
	d[1] = -v[1];
	d[2] = -v[2];
}

void glm_dvec3_norm(dvec3 d){
	double lensq = glm_dvec3_len2(d);

	if(lensq < (DBL_EPSILON * DBL_EPSILON)){
		return;
	}
	glm_dvec3_divs(d, sqrt(lensq));
}

void glm_dvec3_normto(const dvec3 a, dvec3 d){
	glm_dvec3_copy(a, d);
	glm_dvec3_norm(d);
}

double glm_dvec3_angle(const dvec3 a, const dvec3 b){
	double lensq1 = glm_dvec3_len2(a);
	double lensq2 = glm_dvec3_len2(b);

	if(lensq1 < (DBL_EPSILON * DBL_EPSILON) ||
			lensq2 < (DBL_EPSILON * DBL_EPSILON)){
		return 0.0;
	}


	double norm = 1.0 / (sqrt(lensq1) * sqrt(lensq2));
	double dot = glm_dvec3_dot(a, b) * norm;


	if(dot > 1.0){
		return 0.0;
	} else if(dot < -1.0){
		return M_PI;
	}


	return acos(dot);
}

void glm_dvec3_rotate(dvec3 v, double angle, const dvec3 axis){
	double lensq = glm_dvec3_len2(axis);

	if(lensq < (DBL_EPSILON * DBL_EPSILON)){
		return;
	}

	dvec3 k, crossAxis;
	glm_dvec3_normto(axis, k);

	glm_dvec3_cross(k, v, crossAxis);
	double dotAxis = glm_dvec3_dot(k, v);
	double c = cos(angle);
	double s = sin(angle);
	double t = dotAxis * (1.0 - c);
	v[0] = v[0] * c + crossAxis[0] * s + k[0] * t;
	v[1] = v[1] * c + crossAxis[1] * s + k[1] * t;
	v[2] = v[2] * c + crossAxis[2] * s + k[2] * t;
}

void glm_dvec3_proj(const dvec3 a, const dvec3 b, dvec3 d){
	double lensq = glm_dvec3_len2(b);

	if(lensq < (DBL_EPSILON * DBL_EPSILON)){
		glm_dvec3_zero(d);
		return;
	}

	double dot = glm_dvec3_dot(a, b) / lensq;
	d[0] = dot * b[0];
	d[1] = dot * b[1];
	d[2] = dot * b[2];
}

void glm_dvec3_center(const dvec3 a, const dvec3 b, dvec3 d){
	glm_dvec3_addto(a, b, d);
	glm_dvec3_scaleto(d, .5f, d);
}

double glm_dvec3_dist2(const dvec3 a, const dvec3 b){
	dvec3 d;
	glm_dvec3_subto(b, a, d);
	return glm_dvec3_len2(d);
}

double glm_dvec3_dist(const dvec3 a, const dvec3 b){
	return sqrt(glm_dvec3_dist2(a, b));
}

void glm_dvec3_ortho(const dvec3 v, dvec3 d){
	double ign;
	double modto = modf(fabsf(v[0]) + .5f, &ign);
	d[0] = -v[1];
	d[1] = v[0] - modto * v[2];
	d[2] = modto * v[1];
}

void glm_dvec3_clamp(dvec3 d, double min, double max){
	d[0] = d[0] > max ? max : d[0] < min ? min : d[0];
	d[1] = d[1] > max ? max : d[1] < min ? min : d[1];
	d[2] = d[2] > max ? max : d[2] < min ? min : d[2];
}

void glm_dvec3_clampto(const dvec3 v, double min, double max, dvec3 d){
	d[0] = v[0] > max ? max : v[0] < min ? min : v[0];
	d[1] = v[1] > max ? max : v[1] < min ? min : v[1];
	d[2] = v[2] > max ? max : v[2] < min ? min : v[2];
}

void glm_dvec3_lerp(const dvec3 a, const dvec3 b, double t, dvec3 d){
	t = t > 1.0 ? 1.0 : t < 0.0 ? 0.0 : t;

	d[0] = a[0] + t * (b[0] - a[0]);
	d[1] = a[1] + t * (b[1] - a[1]);
	d[2] = a[2] + t * (b[2] - a[2]);
}

void glm_dvec3_faceforward(const dvec3 a, const dvec3 b,
	 const dvec3 ref, dvec3 d){
	if(glm_dvec3_dot(b, ref) < 0.0){
		glm_dvec3_copy(a, d);
	} else {
		glm_dvec3_negto(a, d);
	}
}

void glm_dvec3_reflect(const dvec3 a, const dvec3 n, dvec3 d){
	double dot = glm_dvec3_dot(a, n) * 2;
	d[0] = a[0] - dot * n[0];
	d[1] = a[1] - dot * n[1];
	d[2] = a[2] - dot * n[2];
}

bool glm_dvec3_refract(const dvec3 a, const dvec3 n, double eta, dvec3 d){
	double ndi = glm_dvec3_dot(n, a);
	double c = eta * ndi;
	double k = 1.0 - eta * eta + c * c;
	if(k < 0.0){
		glm_dvec3_zero(d);
		return false;
	}
	double t = -c - sqrt(k);
	d[0] = eta * a[0] + t * n[0];
	d[1] = eta * a[1] + t * n[1];
	d[2] = eta * a[2] + t * n[2];
	return true;
}

void glm_dvec4(const double* __restrict v, dvec4 d){
	if(!v){
		d[0] = d[1] = d[2] = d[3] = 0.0;
		return;
	}
	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
	d[3] = v[3];
}

void glm_dvec4_fill(dvec4 d, const double s){
	d[0] = d[1] = d[2] = d[3] = s;
}

void glm_dvec4_from_v3(const dvec3 v, const double last, dvec4 d){
	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
	d[3] = last;
}

void glm_dvec4_copy(const dvec4 a, dvec4 d){
	d[0] = a[0];
	d[1] = a[1];
	d[2] = a[2];
	d[3] = a[3];
}

void glm_dvec4_zero(dvec4 d){
	d[0] = d[1] = d[2] = d[3] = 0.0;
}

void glm_dvec4_one(dvec4 d){
	d[0] = d[1] = d[2] = d[3] = 1.0;
}

double glm_dvec4_dot(const dvec4 a, const dvec4 b){
	return (a[0] * b[0]) + (a[1] * b[1]) +
		(a[2] * b[2]) + (a[3] * b[3]);
}

double glm_dvec4_len2(const dvec4 a){
	return glm_dvec4_dot(a, a);
}

double glm_dvec4_len(const dvec4 a){
	return sqrt(glm_dvec4_len2(a));
}

void glm_dvec4_addto(const dvec4 a, const dvec4 b, dvec4 d){
	d[0] = a[0] + b[0];
	d[1] = a[1] + b[1];
	d[2] = a[2] + b[2];
	d[3] = a[3] + b[3];
}

void glm_dvec4_addsto(const dvec4 a, const double s, dvec4 d){
	d[0] = a[0] + s;
	d[1] = a[1] + s;
	d[2] = a[2] + s;
	d[3] = a[3] + s;
}

void glm_dvec4_subto(const dvec4 a, const dvec4 b, dvec4 d){
	d[0] = a[0] - b[0];
	d[1] = a[1] - b[1];
	d[2] = a[2] - b[2];
	d[3] = a[3] - b[3];
}

void glm_dvec4_substo(const dvec4 a, const double s, dvec4 d){
	d[0] = a[0] - s;
	d[1] = a[1] - s;
	d[2] = a[2] - s;
	d[3] = a[3] - s;
}

void glm_dvec4_multo(const dvec4 a, const dvec4 b, dvec4 d){
	d[0] = a[0] * b[0];
	d[1] = a[1] * b[1];
	d[2] = a[2] * b[2];
	d[3] = a[3] * b[3];
}

void glm_dvec4_scaleto(const dvec4 a, const double s, dvec4 d){
	d[0] = a[0] * s;
	d[1] = a[1] * s;
	d[2] = a[2] * s;
	d[3] = a[3] * s;
}

void glm_dvec4_scaleto_as(const dvec4 a, const double s, dvec4 d){
	double lensq = glm_dvec4_len2(a);
	if(lensq < (DBL_EPSILON * DBL_EPSILON)){
		glm_dvec4_zero(d);
		return;
	}
	glm_dvec4_scaleto(a, s / sqrt(lensq), d);
}

void glm_dvec4_divto(const dvec4 a, const dvec4 b, dvec4 d){
	d[0] = a[0] / b[0];
	d[1] = a[1] / b[1];
	d[2] = a[2] / b[2];
	d[3] = a[3] / b[3];
}

void glm_dvec4_divsto(const dvec4 a, const double s, dvec4 d){
	d[0] = a[0] / s;
	d[1] = a[1] / s;
	d[2] = a[2] / s;
	d[3] = a[3] / s;
}

void glm_dvec4_add(dvec4 a, const dvec4 b){
	a[0] += b[0];
	a[1] += b[1];
	a[2] += b[2];
	a[3] += b[3];
}

void glm_dvec4_adds(dvec4 a, const double s){
	a[0] += s;
	a[1] += s;
	a[2] += s;
	a[3] += s;
}


void glm_dvec4_sub(dvec4 a, const dvec4 b){
	a[0] -= b[0];
	a[1] -= b[1];
	a[2] -= b[2];
	a[3] -= b[3];
}

void glm_dvec4_subs(dvec4 a, const double s){
	a[0] -= s;
	a[1] -= s;
	a[2] -= s;
	a[3] -= s;
}


void glm_dvec4_mul(dvec4 a, const dvec4 b){
	a[0] *= b[0];
	a[1] *= b[1];
	a[2] *= b[2];
	a[3] *= b[3];
}

void glm_dvec4_scale(dvec4 a, const double s){
	a[0] *= s;
	a[1] *= s;
	a[2] *= s;
	a[3] *= s;
}

void glm_dvec4_div(dvec4 a, const dvec4 b){
	a[0] /= b[0];
	a[1] /= b[1];
	a[2] /= b[2];
	a[3] /= b[3];
}

void glm_dvec4_divs(dvec4 a, const double s){
	a[0] /= s;
	a[1] /= s;
	a[2] /= s;
	a[3] /= s;
}

void glm_dvec4_max(dvec4 a, const dvec4 b){
	a[0] = a[0] > b[0] ? a[0] : b[0];
	a[1] = a[1] > b[1] ? a[1] : b[1];
	a[2] = a[2] > b[2] ? a[2] : b[2];
	a[3] = a[3] > b[3] ? a[3] : b[3];
}

void glm_dvec4_min(dvec4 a, const dvec4 b){
	a[0] = a[0] < b[0] ? a[0] : b[0];
	a[1] = a[1] < b[1] ? a[1] : b[1];
	a[2] = a[2] < b[2] ? a[2] : b[2];
	a[3] = a[3] < b[3] ? a[3] : b[3];
}

void glm_dvec4_maxto(const dvec4 a, const dvec4 b, dvec4 d){
	d[0] = a[0] > b[0] ? a[0] : b[0];
	d[1] = a[1] > b[1] ? a[1] : b[1];
	d[2] = a[2] > b[2] ? a[2] : b[2];
	d[3] = a[3] > b[3] ? a[3] : b[3];
}

void glm_dvec4_minto(const dvec4 a, const dvec4 b, dvec4 d){
	d[0] = a[0] < b[0] ? a[0] : b[0];
	d[1] = a[1] < b[1] ? a[1] : b[1];
	d[2] = a[2] < b[2] ? a[2] : b[2];
	d[3] = a[3] < b[3] ? a[3] : b[3];
}

void glm_dvec4_neg(dvec4 v){
	v[0] = -v[0];
	v[1] = -v[1];
	v[2] = -v[2];
	v[3] = -v[3];
}

void glm_dvec4_negto(const dvec4 v, dvec4 d){
	d[0] = -v[0];
	d[1] = -v[1];
	d[2] = -v[2];
	d[3] = -v[3];
}

void glm_dvec4_norm(dvec4 v){
	double lensq = glm_dvec4_len2(v);
	if(lensq < (DBL_EPSILON * DBL_EPSILON)){
		glm_dvec4_zero(v);
		return;
	}
	double len = sqrt(lensq);
	glm_dvec4_divs(v, len);
}

void glm_dvec4_normto(const dvec4 v, dvec4 d){
	glm_dvec4_copy(v, d);
	glm_dvec4_norm(d);
}

double glm_dvec4_dist2(const dvec4 a, const dvec4 b){
	dvec4 d;
	glm_dvec4_subto(a, b, d);
	return glm_dvec4_len2(d);
}

double glm_dvec4_dist(const dvec4 a, const dvec4 b){
	double dist2 = glm_dvec4_dist2(a, b);
	if(dist2 < (DBL_EPSILON * DBL_EPSILON)){
		return 0.0;
	}

	return sqrt(dist2);
}

void glm_dvec4_clamp(dvec4 v, const double min, const double max){
	v[0] = v[0] > max ? max : v[0] < min ? min : v[0];
	v[1] = v[1] > max ? max : v[1] < min ? min : v[1];
	v[2] = v[2] > max ? max : v[2] < min ? min : v[2];
	v[3] = v[3] > max ? max : v[3] < min ? min : v[3];
}

void glm_dvec4_clampto(const dvec4 v, const double min, const double max, dvec4 d){
	d[0] = v[0] > max ? max : v[0] < min ? min : v[0];
	d[1] = v[1] > max ? max : v[1] < min ? min : v[1];
	d[2] = v[2] > max ? max : v[2] < min ? min : v[2];
	d[3] = v[3] > max ? max : v[3] < min ? min : v[3];
}

void glm_dvec4_lerp(const dvec4 a, const dvec4 b, double t, dvec4 d){
	t = t > 1.0 ? 1.0 : t < 0.0 ? 0.0 : t;

	d[0] = a[0] + t * (b[0] - a[0]);
	d[1] = a[1] + t * (b[1] - a[1]);
	d[2] = a[2] + t * (b[2] - a[2]);
	d[3] = a[3] + t * (b[3] - a[3]);
}

void glm_dvec4_cubic(const double s, dvec4 d){
	double ss = s*s;

	d[0] = ss * s;
	d[1] = ss;
	d[2] = s;
	d[3] = 1.0;
}

void glm_dvec4_reflect(const dvec4 a, const dvec4 n, dvec4 d){
	double dot = glm_dvec4_dot(a, n) * 2;
	d[0] = a[0] - dot * n[0];
	d[1] = a[1] - dot * n[1];
	d[2] = a[2] - dot * n[2];
	d[3] = a[3] - dot * n[3];
}

bool glm_dvec4_refract(const dvec4 a, const dvec4 n, const double eta, dvec4 d){
	double ndi = glm_dvec4_dot(n, a);
	double c = eta * ndi;
	double k = 1.0 - eta * eta + c * c;
	if(k < 0.0){
		glm_dvec4_zero(d);
		return false;
	}
	double t = -c - sqrt(k);
	d[0] = eta * a[0] + t * n[0];
	d[1] = eta * a[1] + t * n[1];
	d[2] = eta * a[2] + t * n[2];
	d[3] = eta * a[3] + t * n[3];
	return true;

}


void glm_ivec2(const int32_t* __restrict v, ivec2 d){
	if(!v) return;
	d[0] = v[0];
	d[1] = v[1];
}

void glm_ivec2_fill(ivec2 d, const int32_t s){
	d[0] = d[1] = s;
}

void glm_ivec2_copy(const ivec2 a, ivec2 d){
	d[0] = a[0];
	d[1] = a[1];
}

void glm_ivec2_zero(ivec2 d){
	d[0] = d[1] = 0;
}

void glm_ivec2_one(ivec2 d){
	d[0] = d[1] = 1;
}

int32_t glm_ivec2_dot(const ivec2 a, const ivec2 b){
	return (a[0] * b[0]) + (a[1] * b[1]);
}

int32_t glm_ivec2_cross(const ivec2 a, const ivec2 b){
	return (a[0] * b[1]) - (a[1] * b[0]);
}

int32_t glm_ivec2_len2(const ivec2 a){
	return glm_ivec2_dot(a, a);
}

int32_t glm_ivec2_len(const ivec2 a){
	int32_t len2 = glm_ivec2_len2(a);
	if(len2 <= 0){
		return 0;
	}
	return (int32_t)sqrt(len2);
}

void glm_ivec2_addto(const ivec2 a, const ivec2 b, ivec2 d){
	d[0] = a[0] + b[0];
	d[1] = a[1] + b[1];
}

void glm_ivec2_addsto(const ivec2 a, const int32_t s, ivec2 d){
	d[0] = a[0] + s;
	d[1] = a[1] + s;
}

void glm_ivec2_subto(const ivec2 a, const ivec2 b, ivec2 d){
	d[0] = a[0] - b[0];
	d[1] = a[1] - b[1];
}

void glm_ivec2_substo(const ivec2 a, const int32_t s, ivec2 d){
	d[0] = a[0] - s;
	d[1] = a[1] - s;
}

void glm_ivec2_multo(const ivec2 a, const ivec2 b, ivec2 d){
	d[0] = a[0] * b[0];
	d[1] = a[1] * b[1];
}

void glm_ivec2_scaleto(const ivec2 a, const int32_t s, ivec2 d){
	d[0] = a[0] * s;
	d[1] = a[1] * s;
}

void glm_ivec2_divto(const ivec2 a, const ivec2 b, ivec2 d){
	d[0] = a[0] / b[0];
	d[1] = a[1] / b[1];
}

void glm_ivec2_divsto(const ivec2 a, const int32_t s, ivec2 d){
	d[0] = a[0] / s;
	d[1] = a[1] / s;
}

void glm_ivec2_modto(const ivec2 a, const ivec2 b, ivec2 d){
	d[0] = a[0] % b[0];
	d[1] = a[1] % b[1];
}

void glm_ivec2_modsto(const ivec2 a, const int32_t s, ivec2 d){
	d[0] = a[0] % s;
	d[1] = a[1] % s;
}


void glm_ivec2_add(ivec2 a, const ivec2 b){
	a[0] += b[0];
	a[1] += b[1];
}

void glm_ivec2_adds(ivec2 a, const int32_t s){
	a[0] += s;
	a[1] += s;
}

void glm_ivec2_sub(ivec2 a, const ivec2 b){
	a[0] -= b[0];
	a[1] -= b[1];
}

void glm_ivec2_subs(ivec2 a, const int32_t s){
	a[0] -= s;
	a[1] -= s;
}

void glm_ivec2_mul(ivec2 a, const ivec2 b){
	a[0] *= b[0];
	a[1] *= b[1];
}

void glm_ivec2_scale(ivec2 a, const int32_t s){
	a[0] *= s;
	a[1] *= s;
}

void glm_ivec2_div(ivec2 a, const ivec2 b){
	a[0] /= b[0];
	a[1] /= b[1];
}

void glm_ivec2_divs(ivec2 a, const int32_t s){
	a[0] /= s;
	a[1] /= s;
}

void glm_ivec2_mod(ivec2 a, const ivec2 b){
	a[0] %= b[0];
	a[1] %= b[1];
}

void glm_ivec2_mods(ivec2 a, const int32_t s){
	a[0] %= s;
	a[1] %= s;
}

int32_t glm_ivec2_dist2(const ivec2 a, const ivec2 b){
	ivec2 d;
	glm_ivec2_subto(a, b, d);
	return glm_ivec2_len2(d);
}

int32_t glm_ivec2_dist(const ivec2 a, const ivec2 b){
	int32_t dist2 = glm_ivec2_dist2(a, b);
	if(dist2 <= 0){
		return 0;
	}

	return (int32_t)sqrt(dist2);
}

void glm_ivec2_max(ivec2 a, const ivec2 b){
	a[0] = a[0] > b[0] ? a[0] : b[0];
	a[1] = a[1] > b[1] ? a[1] : b[1];
}

void glm_ivec2_min(ivec2 a, const ivec2 b){
	a[0] = a[0] < b[0] ? a[0] : b[0];
	a[1] = a[1] < b[1] ? a[1] : b[1];

}

void glm_ivec2_maxto(const ivec2 a, const ivec2 b, ivec2 d){
	d[0] = a[0] > b[0] ? a[0] : b[0];
	d[1] = a[1] > b[1] ? a[1] : b[1];
}

void glm_ivec2_minto(const ivec2 a, const ivec2 b, ivec2 d){
	d[0] = a[0] < b[0] ? a[0] : b[0];
	d[1] = a[1] < b[1] ? a[1] : b[1];

}

void glm_ivec2_clamp(ivec2 a, const int32_t min, const int32_t max){
	a[0] = a[0] < min ? min : a[0] > max ? max : a[0];
	a[1] = a[1] < min ? min : a[1] > max ? max : a[1];
}

void glm_ivec2_clampto(const ivec2 a, const int32_t min, const int32_t max, ivec2 d){
	d[0] = a[0] < min ? min : a[0] > max ? max : a[0];
	d[1] = a[1] < min ? min : a[1] > max ? max : a[1];
}


void glm_ivec2_abs(ivec2 a){
	a[0] = abs(a[0]);
	a[1] = abs(a[1]);
}

bool glm_ivec2_eq(const ivec2 a, const ivec2 b){
	return a[0] == b[0] && a[1] == b[1];
}

bool glm_ivec2_eqs(const ivec2 a, const int32_t s){
	return a[0] == s && a[1] == s;
}

void glm_ivec3(const int32_t* __restrict v, ivec3 d){
	if(!v){
		d[0] = d[1] = d[2] = 0;
		return;
	}
	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
}

void glm_ivec3_from_i2(const ivec2 a, const int32_t last, ivec3 d){
	d[0] = a[0];
	d[1] = a[1];
	d[2] = last;
}

void glm_ivec3_from_i4(const ivec4 a, ivec3 d){
	d[0] = a[0];
	d[1] = a[1];
	d[2] = a[2];
}

void glm_ivec3_fill(ivec3 d, const int32_t s){
	d[0] = d[1] = d[2] = s;
}

void glm_ivec3_copy(const ivec3 a, ivec3 d){
	d[0] = a[0];
	d[1] = a[1];
	d[2] = a[2];
}

void glm_ivec3_zero(ivec3 d){
	d[0] = d[1] = d[2] = 0;
}

void glm_ivec3_one(ivec3 d){
	d[0] = d[1] = d[2] = 1;
}

int32_t glm_ivec3_dot(const ivec3 a, const ivec3 b){
	return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
}

void glm_ivec3_cross(const ivec3 a, const ivec3 b, ivec3 d){
	d[0] = a[1] * b[2] - a[2] * b[1];
	d[1] = a[0] * b[2] - a[2] * b[0];
	d[2] = a[0] * b[1] - a[1] * b[0];
}

int32_t glm_ivec3_len2(const ivec3 a){
	return glm_ivec3_dot(a, a);
}

int32_t glm_ivec3_len(const ivec3 a){
	int32_t len2 = glm_ivec3_len2(a);
	if(len2 <= 0) return 0;
	return sqrtf(len2);
}

void glm_ivec3_addto(const ivec3 a, const ivec3 b, ivec3 d){
	d[0] = a[0] + b[0];
	d[1] = a[1] + b[1];
	d[2] = a[2] + b[2];
}

void glm_ivec3_addsto(const ivec3 a, const int32_t s, ivec3 d){
	d[0] = a[0] + s;
	d[1] = a[1] + s;
	d[2] = a[2] + s;
}

void glm_ivec3_subto(const ivec3 a, const ivec3 b, ivec3 d){
	d[0] = a[0] - b[0];
	d[1] = a[1] - b[1];
	d[2] = a[2] - b[2];
}

void glm_ivec3_substo(const ivec3 a, const int32_t s, ivec3 d){
	d[0] = a[0] - s;
	d[1] = a[1] - s;
	d[2] = a[2] - s;
}

void glm_ivec3_multo(const ivec3 a, const ivec3 b, ivec3 d){
	d[0] = a[0] * b[0];
	d[1] = a[1] * b[1];
	d[2] = a[2] * b[2];
}

void glm_ivec3_scaleto(const ivec3 a, const int32_t s, ivec3 d){
	d[0] = a[0] * s;
	d[1] = a[1] * s;
	d[2] = a[2] * s;
}

void glm_ivec3_divto(const ivec3 a, const ivec3 b, ivec3 d){
	d[0] = a[0] / b[0];
	d[1] = a[1] / b[1];
	d[2] = a[2] / b[2];
}

void glm_ivec3_divsto(const ivec3 a, const int32_t s, ivec3 d){
	d[0] = a[0] / s;
	d[1] = a[1] / s;
	d[2] = a[2] / s;
}

void glm_ivec3_modto(const ivec3 a, const ivec3 b, ivec3 d){
	d[0] = a[0] % b[0];
	d[1] = a[1] % b[1];
	d[2] = a[2] % b[2];
}

void glm_ivec3_modsto(const ivec3 a, const int32_t s, ivec3 d){
	d[0] = a[0] % s;
	d[1] = a[1] % s;
	d[2] = a[2] % s;
}

void glm_ivec3_add(ivec3 a, const ivec3 b){
	a[0] += b[0];
	a[1] += b[1];
	a[2] += b[2];
}

void glm_ivec3_adds(ivec3 a, const int32_t s){
	a[0] += s;
	a[1] += s;
	a[2] += s;
}

void glm_ivec3_sub(ivec3 a, const ivec3 b){
	a[0] -= b[0];
	a[1] -= b[1];
	a[2] -= b[2];
}

void glm_ivec3_subs(ivec3 a, const int32_t s){
	a[0] -= s;
	a[1] -= s;
	a[2] -= s;
}

void glm_ivec3_mul(ivec3 a, const ivec3 b){
	a[0] *= b[0];
	a[1] *= b[1];
	a[2] *= b[2];
}

void glm_ivec3_scale(ivec3 a, const int32_t s){
	a[0] *= s;
	a[1] *= s;
	a[2] *= s;
}

void glm_ivec3_div(ivec3 a, const ivec3 b){
	a[0] /= b[0];
	a[1] /= b[1];
	a[2] /= b[2];
}

void glm_ivec3_divs(ivec3 a, const int32_t s){
	a[0] /= s;
	a[1] /= s;
	a[2] /= s;
}

void glm_ivec3_mod(ivec3 a, const ivec3 b){
	a[0] %= b[0];
	a[1] %= b[1];
	a[2] %= b[2];
}

void glm_ivec3_mods(ivec3 a, const int32_t s){
	a[0] %= s;
	a[1] %= s;
	a[2] %= s;
}

int32_t glm_ivec3_dist2(const ivec3 a, const ivec3 b){
	ivec3 d;
	glm_ivec3_subto(a, b, d);
	return glm_ivec3_len2(d);
}

int32_t glm_ivec3_dist(const ivec3 a, const ivec3 b){
	int32_t dist2 = glm_ivec3_dist2(a, b);
	if(dist2 <= 0) return 0;
	return (int32_t)sqrt(dist2);
}

void glm_ivec3_max(ivec3 a, const ivec3 b){
	a[0] = a[0] > b[0] ? a[0] : b[0];
	a[1] = a[1] > b[1] ? a[1] : b[1];
	a[2] = a[2] > b[2] ? a[2] : b[2];
}
void glm_ivec3_min(ivec3 a, const ivec3 b){
	a[0] = a[0] < b[0] ? a[0] : b[0];
	a[1] = a[1] < b[1] ? a[1] : b[1];
	a[2] = a[2] < b[2] ? a[2] : b[2];
}

void glm_ivec3_maxto(const ivec3 a, const ivec3 b, ivec3 d){
	d[0] = a[0] > b[0] ? a[0] : b[0];
	d[1] = a[1] > b[1] ? a[1] : b[1];
	d[2] = a[2] > b[2] ? a[2] : b[2];
}
void glm_ivec3_minto(const ivec3 a, const ivec3 b, ivec3 d){
	d[0] = a[0] < b[0] ? a[0] : b[0];
	d[1] = a[1] < b[1] ? a[1] : b[1];
	d[2] = a[2] < b[2] ? a[2] : b[2];
}

void glm_ivec3_clamp(ivec3 a, const int32_t min, const int32_t max){
	a[0] = a[0] > max ? max : a[0] < min ? min : a[0];
	a[1] = a[1] > max ? max : a[1] < min ? min : a[1];
	a[2] = a[2] > max ? max : a[2] < min ? min : a[2];
}

void glm_ivec3_clampto(const ivec3 a, const int32_t min, const int32_t max, ivec3 d){
	d[0] = a[0] > max ? max : a[0] < min ? min : a[0];
	d[1] = a[1] > max ? max : a[1] < min ? min : a[1];
	d[2] = a[2] > max ? max : a[2] < min ? min : a[2];
}

void glm_ivec3_abs(ivec3 a){
	a[0] = abs(a[0]);
	a[1] = abs(a[1]);
	a[2] = abs(a[2]);
}

bool glm_ivec3_eq(const ivec3 a, const ivec3 b){
	return a[0] == b[0] && a[1] == b[1] && a[2] == b[2];
}

bool glm_ivec3_eqs(const ivec3 a, const int32_t s){
	return a[0] == s && a[1] == s && a[2] == s;	
}

void glm_ivec4(const int32_t* __restrict v, ivec4 d){
	if(!v){
		d[0] = d[1] = d[2] = d[3] = 0;
		return;
	}
	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
	d[3] = v[3];
}



void glm_ivec4_from_i3(const ivec3 a, const int32_t last, ivec4 d){
	d[0] = a[0];
	d[1] = a[1];
	d[2] = a[2];
	d[3] = last;
}

void glm_ivec4_fill(ivec4 d, const int32_t s){
	d[0] = d[1] = d[2] = d[3] = s;
}

void glm_ivec4_copy(const ivec4 a, ivec4 d){
	d[0] = a[0];
	d[1] = a[1];
	d[2] = a[2];
	d[3] = a[3];
}

void glm_ivec4_zero(ivec4 d){
	d[0] = d[1] = d[2] = d[3] = 0;
}

void glm_ivec4_one(ivec4 d){
	d[0] = d[1] = d[2] = d[3] = 1;
}

int32_t glm_ivec4_dot(const ivec4 a, const ivec4 b){
	return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
}

int32_t glm_ivec4_len2(const ivec4 a){
	return glm_ivec4_dot(a, a);
}

int32_t glm_ivec4_len(const ivec4 a){
	int32_t len2 = glm_ivec4_len2(a);
	if(len2 <= 0) return 0;
	return sqrtf(len2);
}

void glm_ivec4_addto(const ivec4 a, const ivec4 b, ivec4 d){
	d[0] = a[0] + b[0];
	d[1] = a[1] + b[1];
	d[2] = a[2] + b[2];
	d[3] = a[3] + b[3];
}

void glm_ivec4_addsto(const ivec4 a, const int32_t s, ivec4 d){
	d[0] = a[0] + s;
	d[1] = a[1] + s;
	d[2] = a[2] + s;
	d[3] = a[3] + s;
}

void glm_ivec4_subto(const ivec4 a, const ivec4 b, ivec4 d){
	d[0] = a[0] - b[0];
	d[1] = a[1] - b[1];
	d[2] = a[2] - b[2];
	d[3] = a[3] - b[3];
}

void glm_ivec4_substo(const ivec4 a, const int32_t s, ivec4 d){
	d[0] = a[0] - s;
	d[1] = a[1] - s;
	d[2] = a[2] - s;
	d[3] = a[3] - s;
}

void glm_ivec4_multo(const ivec4 a, const ivec4 b, ivec4 d){
	d[0] = a[0] * b[0];
	d[1] = a[1] * b[1];
	d[2] = a[2] * b[2];
	d[3] = a[3] * b[3];
}

void glm_ivec4_scaleto(const ivec4 a, const int32_t s, ivec4 d){
	d[0] = a[0] * s;
	d[1] = a[1] * s;
	d[2] = a[2] * s;
	d[3] = a[3] * s;
}

void glm_ivec4_divto(const ivec4 a, const ivec4 b, ivec4 d){
	d[0] = a[0] / b[0];
	d[1] = a[1] / b[1];
	d[2] = a[2] / b[2];
	d[3] = a[3] / b[3];
}

void glm_ivec4_divsto(const ivec4 a, const int32_t s, ivec4 d){
	d[0] = a[0] / s;
	d[1] = a[1] / s;
	d[2] = a[2] / s;
	d[3] = a[3] / s;
}

void glm_ivec4_modto(const ivec4 a, const ivec4 b, ivec4 d){
	d[0] = a[0] % b[0];
	d[1] = a[1] % b[1];
	d[2] = a[2] % b[2];
	d[3] = a[3] % b[3];
}

void glm_ivec4_modsto(const ivec4 a, const int32_t s, ivec4 d){
	d[0] = a[0] % s;
	d[1] = a[1] % s;
	d[2] = a[2] % s;
	d[3] = a[3] % s;
}

void glm_ivec4_add(ivec4 a, const ivec4 b){
	a[0] += b[0];
	a[1] += b[1];
	a[2] += b[2];
	a[3] += b[3];
}

void glm_ivec4_adds(ivec4 a, const int32_t s){
	a[0] += s;
	a[1] += s;
	a[2] += s;
	a[3] += s;
}

void glm_ivec4_sub(ivec4 a, const ivec4 b){
	a[0] -= b[0];
	a[1] -= b[1];
	a[2] -= b[2];
	a[3] -= b[3];
}

void glm_ivec4_subs(ivec4 a, const int32_t s){
	a[0] -= s;
	a[1] -= s;
	a[2] -= s;
	a[3] -= s;
}

void glm_ivec4_mul(ivec4 a, const ivec4 b){
	a[0] *= b[0];
	a[1] *= b[1];
	a[2] *= b[2];
	a[3] *= b[3];
}

void glm_ivec4_scale(ivec4 a, const int32_t s){
	a[0] *= s;
	a[1] *= s;
	a[2] *= s;
	a[3] *= s;
}

void glm_ivec4_div(ivec4 a, const ivec4 b){
	a[0] /= b[0];
	a[1] /= b[1];
	a[2] /= b[2];
	a[3] /= b[3];
}

void glm_ivec4_divs(ivec4 a, const int32_t s){
	a[0] /= s;
	a[1] /= s;
	a[2] /= s;
	a[3] /= s;
}

void glm_ivec4_mod(ivec4 a, const ivec4 b){
	a[0] %= b[0];
	a[1] %= b[1];
	a[2] %= b[2];
	a[3] %= b[3];
}

void glm_ivec4_mods(ivec4 a, const int32_t s){
	a[0] %= s;
	a[1] %= s;
	a[2] %= s;
	a[3] %= s;
}

int32_t glm_ivec4_dist2(const ivec4 a, const ivec4 b){
	ivec4 d;
	glm_ivec4_subto(a, b, d);
	return glm_ivec4_len2(d);
}

int32_t glm_ivec4_dist(const ivec4 a, const ivec4 b){
	int32_t dist2 = glm_ivec4_dist2(a, b);
	if(dist2 <= 0) return 0;
	return (int32_t)sqrt(dist2);
}

void glm_ivec4_max(ivec4 a, const ivec4 b){
	a[0] = a[0] > b[0] ? a[0] : b[0];
	a[1] = a[1] > b[1] ? a[1] : b[1];
	a[2] = a[2] > b[2] ? a[2] : b[2];
	a[3] = a[3] > b[3] ? a[3] : b[3];
}

void glm_ivec4_min(ivec4 a, const ivec4 b){
	a[0] = a[0] < b[0] ? a[0] : b[0];
	a[1] = a[1] < b[1] ? a[1] : b[1];
	a[2] = a[2] < b[2] ? a[2] : b[2];
	a[3] = a[3] < b[3] ? a[3] : b[3];
}

void glm_ivec4_maxto(const ivec4 a, const ivec4 b, ivec4 d){
	d[0] = a[0] > b[0] ? a[0] : b[0];
	d[1] = a[1] > b[1] ? a[1] : b[1];
	d[2] = a[2] > b[2] ? a[2] : b[2];
	d[3] = a[3] > b[3] ? a[3] : b[3];
}

void glm_ivec4_minto(const ivec4 a, const ivec4 b, ivec4 d){
	d[0] = a[0] < b[0] ? a[0] : b[0];
	d[1] = a[1] < b[1] ? a[1] : b[1];
	d[2] = a[2] < b[2] ? a[2] : b[2];
	d[3] = a[3] < b[3] ? a[3] : b[3];
}

void glm_ivec4_clamp(ivec4 a, const int32_t min, const int32_t max){
	a[0] = a[0] > max ? max : a[0] < min ? min : a[0];
	a[1] = a[1] > max ? max : a[1] < min ? min : a[1];
	a[2] = a[2] > max ? max : a[2] < min ? min : a[2];
	a[3] = a[3] > max ? max : a[3] < min ? min : a[3];
}

void glm_ivec4_clampto(const ivec4 a, const int32_t min, const int32_t max, ivec4 d){
	d[0] = a[0] > max ? max : a[0] < min ? min : a[0];
	d[1] = a[1] > max ? max : a[1] < min ? min : a[1];
	d[2] = a[2] > max ? max : a[2] < min ? min : a[2];
	d[3] = a[3] > max ? max : a[3] < min ? min : a[3];
}

void glm_ivec4_abs(ivec4 a){
	a[0] = abs(a[0]);
	a[1] = abs(a[1]);
	a[2] = abs(a[2]);
	a[3] = abs(a[3]);
}

bool glm_ivec4_eq(const ivec4 a, const ivec4 b){
	return a[0] == b[0] && a[1] == b[1] && a[2] == b[2]
		&& a[3] == b[3];
}

bool glm_ivec4_eqs(const ivec4 a, const int32_t s){
	return a[0] == s && a[1] == s && a[2] == s 
		&& a[3] == s;	
}

void glm_uvec2(const uint32_t* __restrict v, uvec2 d){
	if(!v) return;
	d[0] = v[0];
	d[1] = v[1];
}

void glm_uvec2_from_i2(const ivec2 i, uvec2 d){
	d[0] = i[0];
	d[1] = i[1];
}

void glm_uvec2_fill(uvec2 d, const uint32_t s){
	d[0] = d[1] = s;
}

void glm_uvec2_copy(const uvec2 a, uvec2 d){
	d[0] = a[0];
	d[1] = a[1];
}

void glm_uvec2_zero(uvec2 d){
	d[0] = d[1] = 0;
}

void glm_uvec2_one(uvec2 d){
	d[0] = d[1] = 1;
}

uint32_t glm_uvec2_dot(const uvec2 a, const uvec2 b){
	return (a[0] * b[0]) + (a[1] * b[1]);
}

uint32_t glm_uvec2_cross(const uvec2 a, const uvec2 b){
	return (a[0] * b[1]) - (a[1] * b[0]);
}

uint32_t glm_uvec2_len2(const uvec2 a){
	return glm_uvec2_dot(a, a);
}

uint32_t glm_uvec2_len(const uvec2 a){
	int32_t len2 = glm_uvec2_len2(a);
	if(len2 <= 0){
		return 0;
	}
	return (int32_t)sqrt(len2);
}

void glm_uvec2_addto(const uvec2 a, const uvec2 b, uvec2 d){
	d[0] = a[0] + b[0];
	d[1] = a[1] + b[1];
}

void glm_uvec2_addsto(const uvec2 a, const uint32_t s, uvec2 d){
	d[0] = a[0] + s;
	d[1] = a[1] + s;
}

void glm_uvec2_subto(const uvec2 a, const uvec2 b, uvec2 d){
	d[0] = a[0] - b[0];
	d[1] = a[1] - b[1];
}

void glm_uvec2_substo(const uvec2 a, const uint32_t s, uvec2 d){
	d[0] = a[0] - s;
	d[1] = a[1] - s;
}

void glm_uvec2_multo(const uvec2 a, const uvec2 b, uvec2 d){
	d[0] = a[0] * b[0];
	d[1] = a[1] * b[1];
}

void glm_uvec2_scaleto(const uvec2 a, const uint32_t s, uvec2 d){
	d[0] = a[0] * s;
	d[1] = a[1] * s;
}

void glm_uvec2_divto(const uvec2 a, const uvec2 b, uvec2 d){
	d[0] = a[0] / b[0];
	d[1] = a[1] / b[1];
}

void glm_uvec2_divsto(const uvec2 a, const uint32_t s, uvec2 d){
	d[0] = a[0] / s;
	d[1] = a[1] / s;
}

void glm_uvec2_modto(const uvec2 a, const uvec2 b, uvec2 d){
	d[0] = a[0] % b[0];
	d[1] = a[1] % b[1];
}

void glm_uvec2_modsto(const uvec2 a, const uint32_t s, uvec2 d){
	d[0] = a[0] % s;
	d[1] = a[1] % s;
}


void glm_uvec2_add(uvec2 a, const uvec2 b){
	a[0] += b[0];
	a[1] += b[1];
}

void glm_uvec2_adds(uvec2 a, const uint32_t s){
	a[0] += s;
	a[1] += s;
}

void glm_uvec2_sub(uvec2 a, const uvec2 b){
	a[0] -= b[0];
	a[1] -= b[1];
}

void glm_uvec2_subs(uvec2 a, const uint32_t s){
	a[0] -= s;
	a[1] -= s;
}

void glm_uvec2_mul(uvec2 a, const uvec2 b){
	a[0] *= b[0];
	a[1] *= b[1];
}

void glm_uvec2_scale(uvec2 a, const uint32_t s){
	a[0] *= s;
	a[1] *= s;
}

void glm_uvec2_div(uvec2 a, const uvec2 b){
	a[0] /= b[0];
	a[1] /= b[1];
}

void glm_uvec2_divs(uvec2 a, const uint32_t s){
	a[0] /= s;
	a[1] /= s;
}

void glm_uvec2_mod(uvec2 a, const uvec2 b){
	a[0] %= b[0];
	a[1] %= b[1];
}

void glm_uvec2_mods(uvec2 a, const uint32_t s){
	a[0] %= s;
	a[1] %= s;
}

uint32_t glm_uvec2_dist2(const uvec2 a, const uvec2 b){
	uvec2 d;
	glm_uvec2_subto(a, b, d);
	return glm_uvec2_len2(d);
}

uint32_t glm_uvec2_dist(const uvec2 a, const uvec2 b){
	uint32_t dist2 = glm_ivec2_dist2(a, b);
	if(dist2 <= 0){
		return 0;
	}

	return (uint32_t)sqrt(dist2);
}

void glm_uvec2_max(uvec2 a, const uvec2 b){
	a[0] = a[0] > b[0] ? a[0] : b[0];
	a[1] = a[1] > b[1] ? a[1] : b[1];
}

void glm_uvec2_min(uvec2 a, const uvec2 b){
	a[0] = a[0] < b[0] ? a[0] : b[0];
	a[1] = a[1] < b[1] ? a[1] : b[1];

}

void glm_uvec2_maxto(const uvec2 a, const uvec2 b, uvec2 d){
	d[0] = a[0] > b[0] ? a[0] : b[0];
	d[1] = a[1] > b[1] ? a[1] : b[1];
}

void glm_uvec2_minto(const uvec2 a, const uvec2 b, uvec2 d){
	d[0] = a[0] < b[0] ? a[0] : b[0];
	d[1] = a[1] < b[1] ? a[1] : b[1];

}

void glm_uvec2_clamp(uvec2 a, const uint32_t min, const uint32_t max){
	a[0] = a[0] < min ? min : a[0] > max ? max : a[0];
	a[1] = a[1] < min ? min : a[1] > max ? max : a[1];
}

void glm_uvec2_clampto(const uvec2 a, const uint32_t min, const uint32_t max, uvec2 d){
	d[0] = a[0] < min ? min : a[0] > max ? max : a[0];
	d[1] = a[1] < min ? min : a[1] > max ? max : a[1];
}

bool glm_uvec2_eq(const uvec2 a, const uvec2 b){
	return a[0] == b[0] && a[1] == b[1];
}

bool glm_uvec2_eqs(const uvec2 a, const uint32_t s){
	return a[0] == s && a[1] == s;
}

void glm_uvec3(const uint32_t* __restrict v, uvec3 d){
	if(!v){
		d[0] = d[1] = d[2] = 0;
		return;
	}
	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
}

void glm_uvec3_from_u2(const uvec2 a, const uint32_t last, uvec3 d){
	d[0] = a[0];
	d[1] = a[1];
	d[2] = last;
}

void glm_uvec3_from_i3(const ivec3 i, uvec3 d){
	d[0] = i[0];
	d[1] = i[1];
	d[2] = i[2];
}

void glm_uvec3_from_u4(const uvec4 a, uvec3 d){
	d[0] = a[0];
	d[1] = a[1];
	d[2] = a[2];
}

void glm_uvec3_fill(uvec3 d, const uint32_t s){
	d[0] = d[1] = d[2] = s;
}

void glm_uvec3_copy(const uvec3 a, uvec3 d){
	d[0] = a[0];
	d[1] = a[1];
	d[2] = a[2];
}

void glm_uvec3_zero(uvec3 d){
	d[0] = d[1] = d[2] = 0;
}

void glm_uvec3_one(uvec3 d){
	d[0] = d[1] = d[2] = 1;
}

uint32_t glm_uvec3_dot(const uvec3 a, const uvec3 b){
	return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
}

void glm_uvec3_cross(const uvec3 a, const uvec3 b, uvec3 d){
	d[0] = a[1] * b[2] - a[2] * b[1];
	d[1] = a[0] * b[2] - a[2] * b[0];
	d[2] = a[0] * b[1] - a[1] * b[0];
}

uint32_t glm_uvec3_len2(const uvec3 a){
	return glm_uvec3_dot(a, a);
}

uint32_t glm_uvec3_len(const uvec3 a){
	uint32_t len2 = glm_uvec3_len2(a);
	if(len2 <= 0) return 0;
	return sqrtf(len2);
}

void glm_uvec3_addto(const uvec3 a, const uvec3 b, uvec3 d){
	d[0] = a[0] + b[0];
	d[1] = a[1] + b[1];
	d[2] = a[2] + b[2];
}

void glm_uvec3_addsto(const uvec3 a, const uint32_t s, uvec3 d){
	d[0] = a[0] + s;
	d[1] = a[1] + s;
	d[2] = a[2] + s;
}

void glm_uvec3_subto(const uvec3 a, const uvec3 b, uvec3 d){
	d[0] = a[0] - b[0];
	d[1] = a[1] - b[1];
	d[2] = a[2] - b[2];
}

void glm_uvec3_substo(const uvec3 a, const uint32_t s, uvec3 d){
	d[0] = a[0] - s;
	d[1] = a[1] - s;
	d[2] = a[2] - s;
}

void glm_uvec3_multo(const uvec3 a, const uvec3 b, uvec3 d){
	d[0] = a[0] * b[0];
	d[1] = a[1] * b[1];
	d[2] = a[2] * b[2];
}

void glm_uvec3_scaleto(const uvec3 a, const uint32_t s, uvec3 d){
	d[0] = a[0] * s;
	d[1] = a[1] * s;
	d[2] = a[2] * s;
}

void glm_uvec3_divto(const uvec3 a, const uvec3 b, uvec3 d){
	d[0] = a[0] / b[0];
	d[1] = a[1] / b[1];
	d[2] = a[2] / b[2];
}

void glm_uvec3_divsto(const uvec3 a, const uint32_t s, uvec3 d){
	d[0] = a[0] / s;
	d[1] = a[1] / s;
	d[2] = a[2] / s;
}

void glm_uvec3_modto(const uvec3 a, const uvec3 b, uvec3 d){
	d[0] = a[0] % b[0];
	d[1] = a[1] % b[1];
	d[2] = a[2] % b[2];
}

void glm_uvec3_modsto(const uvec3 a, const uint32_t s, uvec3 d){
	d[0] = a[0] % s;
	d[1] = a[1] % s;
	d[2] = a[2] % s;
}

void glm_uvec3_add(uvec3 a, const uvec3 b){
	a[0] += b[0];
	a[1] += b[1];
	a[2] += b[2];
}

void glm_uvec3_adds(uvec3 a, const uint32_t s){
	a[0] += s;
	a[1] += s;
	a[2] += s;
}

void glm_uvec3_sub(uvec3 a, const uvec3 b){
	a[0] -= b[0];
	a[1] -= b[1];
	a[2] -= b[2];
}

void glm_uvec3_subs(uvec3 a, const uint32_t s){
	a[0] -= s;
	a[1] -= s;
	a[2] -= s;
}

void glm_uvec3_mul(uvec3 a, const uvec3 b){
	a[0] *= b[0];
	a[1] *= b[1];
	a[2] *= b[2];
}

void glm_uvec3_scale(uvec3 a, const uint32_t s){
	a[0] *= s;
	a[1] *= s;
	a[2] *= s;
}

void glm_uvec3_div(uvec3 a, const uvec3 b){
	a[0] /= b[0];
	a[1] /= b[1];
	a[2] /= b[2];
}

void glm_uvec3_divs(uvec3 a, const uint32_t s){
	a[0] /= s;
	a[1] /= s;
	a[2] /= s;
}

void glm_uvec3_mod(uvec3 a, const uvec3 b){
	a[0] %= b[0];
	a[1] %= b[1];
	a[2] %= b[2];
}

void glm_uvec3_mods(uvec3 a, const uint32_t s){
	a[0] %= s;
	a[1] %= s;
	a[2] %= s;
}

uint32_t glm_uvec3_dist2(const uvec3 a, const uvec3 b){
	uvec3 d;
	glm_uvec3_subto(a, b, d);
	return glm_uvec3_len2(d);
}

uint32_t glm_uvec3_dist(const uvec3 a, const uvec3 b){
	uint32_t dist2 = glm_uvec3_dist2(a, b);
	if(dist2 <= 0) return 0;
	return (uint32_t)sqrt(dist2);
}

void glm_uvec3_max(uvec3 a, const uvec3 b){
	a[0] = a[0] > b[0] ? a[0] : b[0];
	a[1] = a[1] > b[1] ? a[1] : b[1];
	a[2] = a[2] > b[2] ? a[2] : b[2];
}
void glm_uvec3_min(uvec3 a, const uvec3 b){
	a[0] = a[0] < b[0] ? a[0] : b[0];
	a[1] = a[1] < b[1] ? a[1] : b[1];
	a[2] = a[2] < b[2] ? a[2] : b[2];
}

void glm_uvec3_maxto(const uvec3 a, const uvec3 b, uvec3 d){
	d[0] = a[0] > b[0] ? a[0] : b[0];
	d[1] = a[1] > b[1] ? a[1] : b[1];
	d[2] = a[2] > b[2] ? a[2] : b[2];
}
void glm_uvec3_minto(const uvec3 a, const uvec3 b, uvec3 d){
	d[0] = a[0] < b[0] ? a[0] : b[0];
	d[1] = a[1] < b[1] ? a[1] : b[1];
	d[2] = a[2] < b[2] ? a[2] : b[2];
}

void glm_uvec3_clamp(uvec3 a, const uint32_t min, const uint32_t max){
	a[0] = a[0] > max ? max : a[0] < min ? min : a[0];
	a[1] = a[1] > max ? max : a[1] < min ? min : a[1];
	a[2] = a[2] > max ? max : a[2] < min ? min : a[2];
}

void glm_uvec3_clampto(const uvec3 a, const uint32_t min, const uint32_t max, uvec3 d){
	d[0] = a[0] > max ? max : a[0] < min ? min : a[0];
	d[1] = a[1] > max ? max : a[1] < min ? min : a[1];
	d[2] = a[2] > max ? max : a[2] < min ? min : a[2];
}

bool glm_uvec3_eq(const uvec3 a, const uvec3 b){
	return a[0] == b[0] && a[1] == b[1] && a[2] == b[2];
}

bool glm_uvec3_eqs(const uvec3 a, const uint32_t s){
	return a[0] == s && a[1] == s && a[2] == s;	
}

void glm_uvec4(const uint32_t* __restrict v, uvec4 d){
	if(!v){
		d[0] = d[1] = d[2] = d[3] = 0;
		return;
	}
	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
	d[3] = v[3];
}

void glm_uvec4_from_i4(const ivec4 i, uvec4 d){
	d[0] = i[0];
	d[1] = i[1];
	d[2] = i[2];
	d[3] = i[3];
}

void glm_uvec4_from_u3(const uvec3 a, const uint32_t last, uvec4 d){
	d[0] = a[0];
	d[1] = a[1];
	d[2] = a[2];
	d[3] = last;
}

void glm_uvec4_fill(uvec4 d, const uint32_t s){
	d[0] = d[1] = d[2] = d[3] = s;
}

void glm_uvec4_copy(const uvec4 a, uvec4 d){
	d[0] = a[0];
	d[1] = a[1];
	d[2] = a[2];
	d[3] = a[3];
}

void glm_uvec4_zero(uvec4 d){
	d[0] = d[1] = d[2] = d[3] = 0;
}

void glm_uvec4_one(uvec4 d){
	d[0] = d[1] = d[2] = d[3] = 1;
}

uint32_t glm_uvec4_dot(const uvec4 a, const uvec4 b){
	return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
}

uint32_t glm_uvec4_len2(const uvec4 a){
	return glm_uvec4_dot(a, a);
}

uint32_t glm_uvec4_len(const uvec4 a){
	uint32_t len2 = glm_uvec4_len2(a);
	if(len2 <= 0) return 0;
	return (uint32_t)sqrtf(len2);
}

void glm_uvec4_addto(const uvec4 a, const uvec4 b, uvec4 d){
	d[0] = a[0] + b[0];
	d[1] = a[1] + b[1];
	d[2] = a[2] + b[2];
	d[3] = a[3] + b[3];
}

void glm_uvec4_addsto(const uvec4 a, const uint32_t s, uvec4 d){
	d[0] = a[0] + s;
	d[1] = a[1] + s;
	d[2] = a[2] + s;
	d[3] = a[3] + s;
}

void glm_uvec4_subto(const uvec4 a, const uvec4 b, uvec4 d){
	d[0] = a[0] - b[0];
	d[1] = a[1] - b[1];
	d[2] = a[2] - b[2];
	d[3] = a[3] - b[3];
}

void glm_uvec4_substo(const uvec4 a, const uint32_t s, uvec4 d){
	d[0] = a[0] - s;
	d[1] = a[1] - s;
	d[2] = a[2] - s;
	d[3] = a[3] - s;
}

void glm_uvec4_multo(const uvec4 a, const uvec4 b, uvec4 d){
	d[0] = a[0] * b[0];
	d[1] = a[1] * b[1];
	d[2] = a[2] * b[2];
	d[3] = a[3] * b[3];
}

void glm_uvec4_scaleto(const uvec4 a, const uint32_t s, uvec4 d){
	d[0] = a[0] * s;
	d[1] = a[1] * s;
	d[2] = a[2] * s;
	d[3] = a[3] * s;
}

void glm_uvec4_divto(const uvec4 a, const uvec4 b, uvec4 d){
	d[0] = a[0] / b[0];
	d[1] = a[1] / b[1];
	d[2] = a[2] / b[2];
	d[3] = a[3] / b[3];
}

void glm_uvec4_divsto(const uvec4 a, const uint32_t s, uvec4 d){
	d[0] = a[0] / s;
	d[1] = a[1] / s;
	d[2] = a[2] / s;
	d[3] = a[3] / s;
}

void glm_uvec4_modto(const uvec4 a, const uvec4 b, uvec4 d){
	d[0] = a[0] % b[0];
	d[1] = a[1] % b[1];
	d[2] = a[2] % b[2];
	d[3] = a[3] % b[3];
}

void glm_uvec4_modsto(const uvec4 a, const uint32_t s, uvec4 d){
	d[0] = a[0] % s;
	d[1] = a[1] % s;
	d[2] = a[2] % s;
	d[3] = a[3] % s;
}

void glm_uvec4_add(uvec4 a, const uvec4 b){
	a[0] += b[0];
	a[1] += b[1];
	a[2] += b[2];
	a[3] += b[3];
}

void glm_uvec4_adds(uvec4 a, const uint32_t s){
	a[0] += s;
	a[1] += s;
	a[2] += s;
	a[3] += s;
}

void glm_uvec4_sub(uvec4 a, const uvec4 b){
	a[0] -= b[0];
	a[1] -= b[1];
	a[2] -= b[2];
	a[3] -= b[3];
}

void glm_uvec4_subs(uvec4 a, const uint32_t s){
	a[0] -= s;
	a[1] -= s;
	a[2] -= s;
	a[3] -= s;
}

void glm_uvec4_mul(uvec4 a, const uvec4 b){
	a[0] *= b[0];
	a[1] *= b[1];
	a[2] *= b[2];
	a[3] *= b[3];
}

void glm_uvec4_scale(uvec4 a, const uint32_t s){
	a[0] *= s;
	a[1] *= s;
	a[2] *= s;
	a[3] *= s;
}

void glm_uvec4_div(uvec4 a, const uvec4 b){
	a[0] /= b[0];
	a[1] /= b[1];
	a[2] /= b[2];
	a[3] /= b[3];
}

void glm_uvec4_divs(uvec4 a, const uint32_t s){
	a[0] /= s;
	a[1] /= s;
	a[2] /= s;
	a[3] /= s;
}

void glm_uvec4_mod(uvec4 a, const uvec4 b){
	a[0] %= b[0];
	a[1] %= b[1];
	a[2] %= b[2];
	a[3] %= b[3];
}

void glm_uvec4_mods(uvec4 a, const uint32_t s){
	a[0] %= s;
	a[1] %= s;
	a[2] %= s;
	a[3] %= s;
}

uint32_t glm_uvec4_dist2(const uvec4 a, const uvec4 b){
	uvec4 d;
	glm_uvec4_subto(a, b, d);
	return glm_uvec4_len2(d);
}

uint32_t glm_uvec4_dist(const uvec4 a, const uvec4 b){
	uint32_t dist2 = glm_uvec4_dist2(a, b);
	if(dist2 <= 0) return 0;
	return (uint32_t)sqrt(dist2);
}

void glm_uvec4_max(uvec4 a, const uvec4 b){
	a[0] = a[0] > b[0] ? a[0] : b[0];
	a[1] = a[1] > b[1] ? a[1] : b[1];
	a[2] = a[2] > b[2] ? a[2] : b[2];
	a[3] = a[3] > b[3] ? a[3] : b[3];
}

void glm_uvec4_min(uvec4 a, const uvec4 b){
	a[0] = a[0] < b[0] ? a[0] : b[0];
	a[1] = a[1] < b[1] ? a[1] : b[1];
	a[2] = a[2] < b[2] ? a[2] : b[2];
	a[3] = a[3] < b[3] ? a[3] : b[3];
}

void glm_uvec4_maxto(const uvec4 a, const uvec4 b, uvec4 d){
	d[0] = a[0] > b[0] ? a[0] : b[0];
	d[1] = a[1] > b[1] ? a[1] : b[1];
	d[2] = a[2] > b[2] ? a[2] : b[2];
	d[3] = a[3] > b[3] ? a[3] : b[3];
}

void glm_uvec4_minto(const uvec4 a, const uvec4 b, uvec4 d){
	d[0] = a[0] < b[0] ? a[0] : b[0];
	d[1] = a[1] < b[1] ? a[1] : b[1];
	d[2] = a[2] < b[2] ? a[2] : b[2];
	d[3] = a[3] < b[3] ? a[3] : b[3];
}

void glm_uvec4_clamp(uvec4 a, const uint32_t min, const uint32_t max){
	a[0] = a[0] > max ? max : a[0] < min ? min : a[0];
	a[1] = a[1] > max ? max : a[1] < min ? min : a[1];
	a[2] = a[2] > max ? max : a[2] < min ? min : a[2];
	a[3] = a[3] > max ? max : a[3] < min ? min : a[3];
}

void glm_uvec4_clampto(const uvec4 a, const uint32_t min, const uint32_t max, uvec4 d){
	d[0] = a[0] > max ? max : a[0] < min ? min : a[0];
	d[1] = a[1] > max ? max : a[1] < min ? min : a[1];
	d[2] = a[2] > max ? max : a[2] < min ? min : a[2];
	d[3] = a[3] > max ? max : a[3] < min ? min : a[3];
}

bool glm_uvec4_eq(const uvec4 a, const uvec4 b){
	return a[0] == b[0] && a[1] == b[1] && a[2] == b[2]
		&& a[3] == b[3];
}

bool glm_uvec4_eqs(const uvec4 a, const uint32_t s){
	return a[0] == s && a[1] == s && a[2] == s 
		&& a[3] == s;	
}

void glm_mat2(const float* __restrict v, mat2 m){
	m[0] = v[0];
	m[1] = v[1];
	m[2] = v[2];
	m[3] = v[3];
}

void glm_mat2_copy(const mat2 m, mat2 d){
	d[0] = m[0];
	d[1] = m[1];
	d[2] = m[2];
	d[3] = m[3];
}

void glm_mat2_identity(mat2 m){
	m[0] = 1.f;
	m[3] = 1.f;
}

void glm_mat2_identity_array(mat2* __restrict m, const size_t count){
	for(size_t i = 0; i < count; ++i){
		m[i][0] = 1.f;
		m[i][3] = 1.f;
	}
}

void glm_mat2_zero(mat2 m){
	m[0] = m[1] = m[2] = m[3] = 0.f;
}

void glm_mat2_multo(const mat2 a, const mat2 b, mat2 d){
	d[0] = a[0] * b[0] + a[2] * b[1];
	d[1] = a[1] * b[0] + a[3] * b[1];
	d[2] = a[0] * b[2] + a[2] * b[3];
	d[3] = a[1] * b[2] + a[3] * b[3];
}

void glm_mat2_mul(mat2 a, const mat2 b){
	float a0 = a[0],a1 = a[1],a2 = a[2],a3 = a[3];
	a[0] = a0 * b[0] + a2 * b[1];
	a[1] = a1 * b[0] + a3 * b[1];
	a[2] = a0 * b[2] + a2 * b[3];
	a[3] = a1 * b[2] + a3 * b[3];
}

void glm_mat2_transto(const mat2 m, mat2 d){
	d[0] = m[0];
	d[1] = m[2];
	d[2] = m[1];
	d[3] = m[3];
}

void glm_mat2_trans(mat2 m){
	float tmp = m[1];
	m[1] = m[2];
	m[2] = tmp;
}

void glm_mat2_mulv(const mat2 m, const vec2 v, vec2 d){
	d[0] = m[0] * v[0] + m[2] * v[1];
	d[1] = m[1] * v[0] + m[3] * v[1];
}

void glm_mat2_scaleto(const mat2 m, const float s, mat2 d){
	d[0] = m[0] * s;
	d[1] = m[1] * s;
	d[2] = m[2] * s;
	d[3] = m[3] * s;
}

void glm_mat2_scale(mat2 m, const float s){
	m[0] *= s;
	m[1] *= s;
	m[2] *= s;
	m[3] *= s;
}

float glm_mat2_det(const mat2 m){
	return (m[0] * m[3]) - (m[2] * m[1]);
}

void glm_mat2_invto(const mat2 m, mat2 d){
	float det = 1.f / glm_mat2_det(m);
	d[0] = m[3] * det;
	d[1] = -m[1] * det;
	d[2] = -m[2] * det;
	d[3] = m[0] * det;
}

void glm_mat2_inv(mat2 m){
	float det = 1.f / glm_mat2_det(m);
	float a0 = m[0],a3 = m[3];
	m[0] = a3 * det;
	m[1] = -m[1] * det;
	m[2] = -m[2] * det;
	m[3] = a0 * det;
}

float glm_mat2_trace(const mat2 m){
	return m[0] + m[3];
}

void glm_mat2_swap_collto(const mat2 m, mat2 d){
	d[0] = m[2];
	d[1] = m[3];
	d[2] = m[0];
	d[3] = m[1];
}

void glm_mat2_swap_coll(mat2 m){
	float a0 = m[0],a1 = m[1],a2 = m[2],a3 = m[3];
	m[0] = a2;
	m[1] = a3;
	m[2] = a0;
	m[3] = a1;
}

void glm_mat2_swap_rowto(const mat2 m, mat2 d){
	d[0] = m[1];
	d[1] = m[0];
	d[2] = m[3];
	d[3] = m[2];
}

void glm_mat2_swap_row(mat2 m){
	float a0 = m[0], a1 = m[1], a2 = m[2], a3 = m[3];
	m[0] = a1;
	m[1] = a0;
	m[2] = a3;
	m[3] = a2;
}

float glm_mat2_rmc(const vec2 r, const mat2 m, const vec2 c){
	vec2 tmp;
	glm_mat2_mulv(m, c, tmp);
	return glm_vec2_dot(r, tmp);
}

void glm_mat2x3(const float* __restrict v, mat2x3 d){
	if(!v){
		d[0] = d[1] = d[2] = d[3] = d[4] = d[5] = 0.f;
		return;
	}

	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
	d[3] = v[3];
	d[4] = v[4];
	d[5] = v[5];
}

void glm_mat2x3_copy(const mat2x3 m, mat2x3 d){
	d[0] = m[0];
	d[1] = m[1];
	d[2] = m[2];
	d[3] = m[3];
	d[4] = m[4];
	d[5] = m[5];
}

void glm_mat2x3_zero(mat2x3 d){
	d[0] = d[1] = d[2] = d[3] = d[4] = d[5] = 0.f;
}

void glm_mat2x3_mul(const mat2x3 a, const mat3x2 b, mat3 d){
	d[0] = a[0] * b[0] + a[3] * b[1];
	d[1] = a[1] * b[0] + a[4] * b[1];
	d[2] = a[2] * b[0] + a[5] * b[1];

	d[3] = a[0] * b[2] + a[3] * b[3];
	d[4] = a[1] * b[2] + a[4] * b[3];
	d[5] = a[2] * b[2] + a[5] * b[3];

	d[6] = a[0] * b[4] + a[3] * b[5];
	d[7] = a[1] * b[4] + a[4] * b[5];
	d[8] = a[2] * b[4] + a[5] * b[5];
}

void glm_mat2x3_mulv(const mat2x3 a, const vec2 b, vec3 d){
	d[0] = a[0] * b[0] + a[3] * b[1];
	d[1] = a[1] * b[0] + a[4] * b[1];
	d[2] = a[2] * b[0] + a[5] * b[1];
}

void glm_mat2x3_trans(const mat2x3 m, mat3x2 d){
	d[0] = m[0];
	d[1] = m[3];
	
	d[2] = m[1];
	d[3] = m[4];

	d[4] = m[2];
	d[5] = m[5];
}

void glm_mat2x3_scale(mat2x3 d, const float s){
	d[0] *= s;
	d[1] *= s;
	d[2] *= s;
	d[3] *= s;
	d[4] *= s;
	d[5] *= s;
}

void glm_mat2x3_scaleto(const mat2x3 m, const float s, mat2x3 d){
	d[0] = m[0] * s;
	d[1] = m[1] * s;
	d[2] = m[2] * s;
	d[3] = m[3] * s;
	d[4] = m[4] * s;
	d[5] = m[5] * s;
}

void glm_mat2x4(const float* __restrict v, mat2x4 d){
	if(!v){
		d[0] = d[1] = d[2] = d[3] = d[4] = d[5] =
			d[6] = d[7] = d[8] = 0.f;
		return;
	}

	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
	d[3] = v[3];
	d[4] = v[4];
	d[5] = v[5];
	d[6] = v[6];
	d[7] = v[7];
}

void glm_mat2x4_copy(const mat2x4 m, mat2x4 d){
	d[0] = m[0];
	d[1] = m[1];
	d[2] = m[2];
	d[3] = m[3];
	d[4] = m[4];
	d[5] = m[5];
	d[6] = m[6];
	d[7] = m[7];

}

void glm_mat2x4_zero(mat2x4 d){
	d[0] = d[1] = d[2] = d[3] = d[4] = d[5] =
		d[6] = d[7] = d[8] = 0.f;
}

void glm_mat2x4_mul(const mat2x4 a, const mat4x2 b, mat4 d){
	d[0] = a[0] * b[0] + a[4] * b[1];
	d[1] = a[1] * b[0] + a[5] * b[1];
	d[2] = a[2] * b[0] + a[6] * b[1];
	d[3] = a[3] * b[0] + a[7] * b[1];

	d[4] = a[0] * b[2] + a[4] * b[3];
	d[5] = a[1] * b[2] + a[5] * b[3];
	d[6] = a[2] * b[2] + a[6] * b[3];
	d[7] = a[3] * b[2] + a[7] * b[3];

	d[8] = a[0] * b[4] + a[4] * b[5];
	d[9] = a[1] * b[4] + a[5] * b[5];
	d[10] = a[2] * b[4] + a[6] * b[5];
	d[11] = a[3] * b[4] + a[7] * b[5];

	d[12] = a[0] * b[6] + a[4] * b[7];
	d[13] = a[1] * b[6] + a[5] * b[7];
	d[14] = a[2] * b[6] + a[6] * b[7];
	d[15] = a[3] * b[6] + a[7] * b[7];
}

void glm_mat2x4_mulv(const mat2x4 a, const vec2 b, vec4 d){
	d[0] = a[0] * b[0] + a[4] * b[1];
	d[1] = a[1] * b[0] + a[5] * b[1];
	d[2] = a[2] * b[0] + a[6] * b[1];
}

void glm_mat2x4_trans(const mat2x4 m, mat4x2 d){
	d[0] = m[0];
	d[1] = m[4];
	d[2] = m[1];
	d[3] = m[5];
	d[4] = m[2];
	d[5] = m[6];
	d[6] = m[3];
	d[7] = m[7];
}

void glm_mat2x4_scale(mat2x4 d, const float s){
	d[0] *= s;
	d[1] *= s;
	d[2] *= s;
	d[3] *= s;
	d[4] *= s;
	d[5] *= s;
	d[6] *= s;
	d[7] *= s;
}

void glm_mat2x4_scaleto(const mat2x4 m, const float s, mat2x4 d){
	d[0] = m[0] * s;
	d[1] = m[1] * s;
	d[2] = m[2] * s;
	d[3] = m[3] * s;
	d[4] = m[4] * s;
	d[5] = m[5] * s;
	d[6] = m[6] * s;
	d[7] = m[7] * s;
}

void glm_mat3(const float* __restrict v, mat3 m){
	if(!v){
		m[0] = m[1] = m[2] = m[3] = m[4] =
			m[5] = m[6] = m[7] = m[8] = 0.f;
		return;
	}

	m[0] = v[0];
	m[1] = v[1];
	m[2] = v[2];
	m[3] = v[3];
	m[4] = v[4];
	m[5] = v[5];
	m[6] = v[6];
	m[7] = v[7];
	m[8] = v[8];
}

void glm_mat3_copy(const mat3 m, mat3 d){
	d[0] = m[0];
	d[1] = m[1];
	d[2] = m[2];
	d[3] = m[3];
	d[4] = m[4];
	d[5] = m[5];
	d[6] = m[6];
	d[7] = m[7];
	d[8] = m[8];

}

void glm_mat3_identity(mat3 m){
	m[0] = m[4] = m[8] = 1.f;
	m[1] = m[2] = m[3] = m[5] = m[6] = m[7] = 0.f;
}

void glm_mat3_identity_array(mat3* __restrict m, const size_t count){
	for(size_t i = 0; i < count; ++i){
		glm_mat3_identity(m[i]);
	}	
}

void glm_mat3_zero(mat3 m){
	m[0] = m[1] = m[2] = m[3] = m[4] =
		m[5] = m[6] = m[7] = m[8] = 0.f;
}

void glm_mat3_multo(const mat3 a, const mat3 b, mat3 d){
	d[0] = a[0] * b[0] + a[3] * b[1] + a[6] * b[2];
	d[1] = a[1] * b[0] + a[4] * b[1] + a[7] * b[2];
	d[2] = a[2] * b[0] + a[5] * b[1] + a[8] * b[2];

	d[3] = a[0] * b[3] + a[3] * b[4] + a[6] * b[5];
	d[4] = a[1] * b[3] + a[4] * b[4] + a[7] * b[5];
	d[5] = a[2] * b[3] + a[5] * b[4] + a[8] * b[5];

	d[6] = a[0] * b[6] + a[3] * b[7] + a[6] * b[8];
	d[7] = a[1] * b[6] + a[4] * b[7] + a[7] * b[8];
	d[8] = a[2] * b[6] + a[5] * b[7] + a[8] * b[8];
}

void glm_mat3_mul(mat3 a, const mat3 b){
	float a0 = a[0], a1 = a[1], a2 = a[2],
	      a3 = a[3], a4 = a[4], a5 = a[5],
	      a6 = a[6], a7 = a[7], a8 = a[8];
	a[0] = a0 * b[0] + a3 * b[1] + a6 * b[2];
	a[1] = a1 * b[0] + a4 * b[1] + a7 * b[2];
	a[2] = a2 * b[0] + a5 * b[1] + a8 * b[2];

	a[3] = a0 * b[3] + a3 * b[4] + a6 * b[5];
	a[4] = a1 * b[3] + a4 * b[4] + a7 * b[5];
	a[5] = a2 * b[3] + a5 * b[4] + a8 * b[5];

	a[6] = a0 * b[6] + a3 * b[7] + a6 * b[8];
	a[7] = a1 * b[6] + a4 * b[7] + a7 * b[8];
	a[8] = a2 * b[6] + a5 * b[7] + a8 * b[8];
	
}

void glm_mat3_transto(const mat3 m, mat3 d){
	d[3] = m[1];
	d[6] = m[2];
	
	d[1] = m[3];

	d[7] = m[5];

	d[2] = m[6];
	d[5] = m[7];
}

void glm_mat3_trans(mat3 m){
	float a3 = m[3], a6 = m[6], a7 = m[7];
	m[3] = m[1];
	m[1] = a3;
	m[6] = m[2];
	m[2] = a6;
	m[7] = m[5];
	m[5] = a7;
}

void glm_mat3_mulv(const mat3 m, const vec3 v, vec3 d){
	d[0] = m[0] * v[0] + m[3] * v[1] + m[6] * v[2];
	d[1] = m[1] * v[0] + m[4] * v[1] + m[7] * v[2];
	d[2] = m[2] * v[0] + m[5] * v[1] + m[8] * v[2];
}

void glm_mat3_scaleto(const mat3 m, const float s, mat3 d){
	d[0] = m[0] * s;
	d[1] = m[1] * s;
	d[2] = m[2] * s;
	d[3] = m[3] * s;
	d[4] = m[4] * s;
	d[5] = m[5] * s;
	d[6] = m[6] * s;
	d[7] = m[7] * s;
	d[8] = m[8] * s;
}

void glm_mat3_scale(mat3 m, const float s){
	m[0] *= s;
	m[1] *= s;
	m[2] *= s;
	m[3] *= s;
	m[4] *= s;
	m[5] *= s;
	m[6] *= s;
	m[7] *= s;
	m[8] *= s;
}

float glm_mat3_det(const mat3 m){
	return (m[0] * m[4] * m[8]) + (m[3] * m[7] * m[2]) + (m[6] * m[1] * m[5]) 
		- (m[6] * m[4] * m[2]) - (m[3] * m[1] * m[8]) - (m[0] * m[7] * m[5]);
}

void glm_mat3_invto(const mat3 m, mat3 d){
	d[0] = (m[4] * m[8]) - (m[7] * m[5]);
	d[1] = -((m[3] * m[8]) - (m[6] * m[5]));
	d[2] = (m[3] * m[7]) - (m[6] * m[4]);
	
	d[3] = -((m[1] * m[8]) - (m[7] * m[2]));
	d[4] = (m[0] * m[8]) - (m[6] * m[2]);
	d[5] = -((m[0] * m[7]) - (m[6] * m[1]));

	d[6] = (m[1] * m[5]) - (m[4] * m[2]);
	d[7] = -((m[0] * m[5]) - (m[3] * m[2]));
	d[8] = (m[0] * m[4]) - (m[3] * m[1]);
}

void glm_mat3_inv(mat3 m){
	mat3 tmp;
	glm_mat3_copy(m, tmp);

	m[0] = (tmp[4] * tmp[8]) - (tmp[7] * tmp[5]);
	m[1] = -((tmp[3] * tmp[8]) - (tmp[6] * tmp[5]));
	m[2] = (tmp[3] * tmp[7]) - (tmp[6] * tmp[4]);
	
	m[3] = -((tmp[1] * tmp[8]) - (tmp[7] * tmp[2]));
	m[4] = (tmp[0] * tmp[8]) - (tmp[6] * tmp[2]);
	m[5] = -((tmp[0] * tmp[7]) - (tmp[6] * tmp[1]));

	m[6] = (tmp[1] * tmp[5]) - (tmp[4] * tmp[2]);
	m[7] = -((tmp[0] * tmp[5]) - (tmp[3] * tmp[2]));
	m[8] = (tmp[0] * tmp[4]) - (tmp[3] * tmp[1]);
}

float glm_mat3_trace(const mat3 m){
	return m[0] + m[4] + m[8];
}

void glm_mat3_swap_collto(const mat3 m, const uint8_t from, const uint8_t to, mat3 d){
	if(to == from) return;
	uint8_t index1 = from * 3;
	if(index1 > 6 || index1 < from) return;
	uint8_t index2 = to * 3;
	if(index2 > 6 || index2 < to) return;
	
	if(index1 == index2) return;

	d[index2] = m[index1];
	d[index2 + 1] = m[index1 + 1];
	d[index2 + 2] = m[index1 + 2];

	d[index1] = m[index2];
	d[index1 + 1] = m[index2 + 1];
	d[index1 + 2] = m[index2 + 2];
}

void glm_mat3_swap_coll(mat3 m, const uint8_t from, const uint8_t to){
	if(to == from) return;
	uint8_t index1 = from * 3;
	if(index1 > 6 || index1 < from) return;
	uint8_t index2 = to * 3;
	if(index2 > 6 || index2 < to) return;
	
	if(index1 == index2) return;

	float a2 = m[index2], a3 = m[index2 + 1], a4 = m[index2 + 2];
	m[index2] = m[index1];
	m[index2 + 1] = m[index1 + 1];
	m[index2 + 2] = m[index1 + 2];

	m[index1] = a2;
	m[index1 + 1] = a3;
	m[index1 + 2] = a4;
}

void glm_mat3_swap_rowto(const mat3 m, const uint8_t from, const uint8_t to, mat3 d){
	if(to == from || to > 2 || from > 2) return;

	d[to] = m[from];
	d[to + 3] = m[from + 3];
	d[to + 6] = m[from + 6];

	d[from] = m[to];
	d[from + 3] = m[to + 3];
	d[from + 6] = m[to + 6];
}

void glm_mat3_swap_row(mat3 m, const uint8_t from, const uint8_t to){
	if(to == from || to > 2 || from > 2) return;

	float a2 = m[to], a3 = m[to + 3], a4 = m[to + 6];

	m[to] = m[from];
	m[to + 3] = m[from + 3];
	m[to + 6] = m[from + 6];

	m[from] = a2;
	m[from + 3] = a3;
	m[from + 6] = a4;
}

float glm_mat3_rmc(const vec3 r, const mat3 m, const vec3 c){
	vec3 tmp;
	glm_mat3_mulv(m, r, tmp);
	return glm_vec3_dot(tmp, c);
}

void glm_mat3_transform(float sx, float sy, float rot, float tx, float ty, mat3 d){
	glm_mat3_identity(d);
	float c = cosf(rot);
	float s = sinf(rot);
	bool sign = signbit(rot);
	d[0] = sx * c;
	d[1] = s;
	d[3] = -s;
	d[4] = sy * c;
	d[6] = tx;
	d[7] = ty;
}

void glm_mat3x2(const float* __restrict v, mat3x2 d){
	if(!v){
		d[0] = d[1] = d[2] =
			d[3] = d[4] = d[5] = 0.f;
		return;
	}

	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
	d[3] = v[3];
	d[4] = v[4];
	d[5] = v[5];
}

void glm_mat3x2_copy(const mat3x2 m, mat3x2 d){
	d[0] = m[0];
	d[1] = m[1];
	d[2] = m[2];
	d[3] = m[3];
	d[4] = m[4];
	d[5] = m[5];
}

void glm_mat3x2_zero(mat3x2 d){
	d[0] = d[1] = d[2] =
		d[3] = d[4] = d[5] = 0.f;
}

void glm_mat3x2_mul(const mat3x2 a, const mat2x3 b, mat2 d){
	d[0] = a[0] * b[0] + a[2] * b[1] + a[4] * b[2];
	d[1] = a[1] * b[0] + a[3] * b[1] + a[5] * b[2];
	d[2] = a[0] * b[3] + a[2] * b[4] + a[4] * b[5];
	d[3] = a[1] * b[3] + a[3] * b[4] + a[5] * b[5];
}

void glm_mat3x2_mulv(const mat3x2 a, const vec3 b, vec2 d){
	d[0] = a[0] * b[0] + a[2] * b[1] + a[4] * b[2];
	d[1] = a[1] * b[0] + a[3] * b[1] + a[5] * b[2];
}

void glm_mat3x2_trans(const mat3x2 m, mat2x3 d){
	d[0] = m[0];
	d[1] = m[2];
	d[2] = m[4];
	d[3] = m[1];
	d[4] = m[3];
	d[5] = m[5];
}

void glm_mat3x2_scale(mat3x2 d, const float s){
	d[0] *= s;
	d[1] *= s;
	d[2] *= s;
	d[3] *= s;
	d[4] *= s;
	d[5] *= s;
}

void glm_mat3x2_scaleto(const mat3x2 m, const float s, mat3x2 d){
	d[0] = m[0] * s;
	d[1] = m[1] * s;
	d[2] = m[2] * s;
	d[3] = m[3] * s;
	d[4] = m[4] * s;
	d[5] = m[5] * s;
}

void glm_mat3x4(const float* __restrict v, mat3x4 d){
	if(!v){
		d[0] = d[1] = d[2] = d[3] = d[4] =
			d[5] = d[6] = d[7] = d[8] = d[9] =
			d[10] = d[11] = d[12] = 0.f;
	}

	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
	d[3] = v[3];
	d[4] = v[4];
	d[5] = v[5];
	d[6] = v[6];
	d[7] = v[7];
	d[8] = v[8];
	d[9] = v[9];
	d[10] = v[10];
	d[11] = v[11];
}

void glm_mat3x4_copy(const mat3x4 m, mat3x4 d){
	d[0] = m[0];
	d[1] = m[1];
	d[2] = m[2];
	d[3] = m[3];
	d[4] = m[4];
	d[5] = m[5];
	d[6] = m[6];
	d[7] = m[7];
	d[8] = m[8];
	d[9] = m[9];
	d[10] = m[10];
	d[11] = m[11];
}

void glm_mat3x4_zero(mat3x4 d){
	d[0] = d[1] = d[2] = d[3] = d[4] =
	d[5] = d[6] = d[7] = d[8] = d[9] =
	d[10] = d[11] = d[12] = 0.f;
}

void glm_mat3x4_mul(const mat3x4 a, const mat4x3 b, mat4 d){
	d[0] = a[0] * b[0] + a[4] * b[1] + a[8] * b[2];
	d[1] = a[1] * b[0] + a[5] * b[1] + a[9] * b[2];
	d[2] = a[2] * b[0] + a[6] * b[1] + a[10] * b[2];
	d[3] = a[3] * b[0] + a[7] * b[1] + a[11] * b[2];

	d[4] = a[0] * b[3] + a[4] * b[4] + a[8] * b[5];
	d[5] = a[1] * b[3] + a[5] * b[4] + a[9] * b[5];
	d[6] = a[2] * b[3] + a[6] * b[4] + a[10] * b[5];
	d[7] = a[3] * b[3] + a[7] * b[4] + a[11] * b[5];

	d[8] = a[0] * b[6] + a[4] * b[7] + a[8] * b[8];
	d[9] = a[1] * b[6] + a[5] * b[7] + a[9] * b[8];
	d[10] = a[2] * b[6] + a[6] * b[7] + a[10] * b[8];
	d[11] = a[3] * b[6] + a[7] * b[7] + a[11] * b[8];

	d[12] = a[0] * b[9] + a[4] * b[10] + a[8] * b[11];
	d[13] = a[1] * b[9] + a[5] * b[10] + a[9] * b[11];
	d[14] = a[2] * b[9] + a[6] * b[10] + a[10] * b[11];
	d[15] = a[3] * b[9] + a[7] * b[10] + a[11] * b[11];
}

void glm_mat3x4_mulv(const mat3x4 a, const vec3 b, vec4 d){
	d[0] = a[0] * b[0] + a[4] * b[1] + a[8] * b[2];
	d[1] = a[1] * b[0] + a[5] * b[1] + a[9] * b[2];
	d[2] = a[2] * b[0] + a[6] * b[1] + a[10] * b[2];
	d[3] = a[3] * b[0] + a[7] * b[1] + a[11] * b[2]; 
}

void glm_mat3x4_trans(const mat3x4 m, mat4x3 d){
	d[0] = m[0];
	d[1] = m[4];
	d[2] = m[8];
	
	d[3] = m[1];
	d[4] = m[5];
	d[5] = m[9];

	d[6] = m[2];
	d[7] = m[6];
	d[8] = m[10];
	
	d[9] = m[3];
	d[10] = m[7];
	d[11] = m[11];
}

void glm_mat3x4_scale(mat3x4 d, const float s){
	d[0] *= s;
	d[1] *= s;
	d[2] *= s;
	d[3] *= s;
	d[4] *= s;
	d[5] *= s;
	d[6] *= s;
	d[7] *= s;
	d[8] *= s;
	d[9] *= s;
	d[10] *= s;
	d[11] *= s;
}

void glm_mat3x4_scaleto(const mat3x4 m, const float s, mat3x4 d){
	d[0] = m[0] * s;
	d[1] = m[1] * s;
	d[2] = m[2] * s;
	d[3] = m[3] * s;
	d[4] = m[4] * s;
	d[5] = m[5] * s;
	d[6] = m[6] * s;
	d[7] = m[7] * s;
	d[8] = m[8] * s;
	d[9] = m[9] * s;
	d[10] = m[10] * s;
	d[11] = m[11] * s;
}

void glm_mat4(const float* __restrict v, mat4 m){
	if(!v){
		m[0] = m[1] = m[2] = m[3] = m[4] =
			m[5] = m[6] = m[7] = m[8] =
			m[9] = m[10] = m[11] = m[12] =
			m[13] = m[14] = m[15] = 0.f;
	}

	m[0] = v[0];
	m[1] = v[1];
	m[2] = v[2];
	m[3] = v[3];

	m[4] = v[4];
	m[5] = v[5];
	m[6] = v[6];
	m[7] = v[7];

	m[8] = v[8];
	m[9] = v[9];
	m[10] = v[10];
	m[11] = v[11];

	m[12] = v[12];
	m[13] = v[13];
	m[14] = v[14];
	m[15] = v[15];
}

void glm_mat4_copy(const mat4 m, mat4 d){
	d[0] = m[0];
	d[1] = m[1];
	d[2] = m[2];
	d[3] = m[3];

	d[4] = m[4];
	d[5] = m[5];
	d[6] = m[6];
	d[7] = m[7];

	d[8] = m[8];
	d[9] = m[9];
	d[10] = m[10];
	d[11] = m[11];

	d[12] = m[12];
	d[13] = m[13];
	d[14] = m[14];
	d[15] = m[15];

}

void glm_mat4_identity(mat4 m){
	m[1] = m[2] = m[3] = m[4] =
	m[6] = m[7] = m[8] =
	m[9] = m[11] = m[12] =
	m[13] = m[14] = 0.f;

	m[0] = m[5] = m[10] = m[15] = 1.f;
}

void glm_mat4_identity_array(mat4* __restrict m, const size_t count){
	for(size_t i = 0; i < count; ++i){
		glm_mat4_identity(m[i]);
	}
}

void glm_mat4_zero(mat4 m){
	m[0] = m[1] = m[2] = m[3] = m[4] =
	m[5] = m[6] = m[7] = m[8] =
	m[9] = m[10] = m[11] = m[12] =
	m[13] = m[14] = m[15] = 0.f;

}

void glm_mat4_pick3(const mat4 m, mat3 d){
	d[0] = m[0];
	d[1] = m[1];
	d[2] = m[2];
	d[3] = m[4];
	d[4] = m[5];
	d[5] = m[6];
	d[6] = m[8];
	d[7] = m[9];
	d[8] = m[10];
}

void glm_mat4_pick3t(const mat4 m, mat3 d){
	d[0] = m[0];
	d[1] = m[4];
	d[2] = m[8];

	d[3] = m[1];
	d[4] = m[5];
	d[5] = m[9];
	
	d[6] = m[2];
	d[7] = m[6];
	d[8] = m[10];
} //transposed

void glm_mat4_ins3(const mat3 m, mat4 d){
	d[0] = m[0];
	d[1] = m[1];
	d[2] = m[2];
	d[4] = m[3];
	d[5] = m[4];
	d[6] = m[5];
	d[8] = m[6];
	d[9] = m[7];
	d[10] = m[8];
} //copy mat3 to mat4 upper left

void glm_mat4_multo(const mat4 a, const mat4 b, mat4 d){
	d[0] = a[0] * b[0] + a[4] * b[1] + a[8] * b[2] + a[12] * b[3];
	d[1] = a[1] * b[0] + a[5] * b[1] + a[9] * b[2] + a[13] * b[3];
	d[2] = a[2] * b[0] + a[6] * b[1] + a[10] * b[2] + a[14] * b[3];
	d[3] = a[3] * b[0] + a[7] * b[1] + a[11] * b[2] + a[15] * b[3];

	d[4] = a[0] * b[4] + a[4] * b[5] + a[8] * b[6] + a[12] * b[7];
	d[5] = a[1] * b[4] + a[5] * b[5] + a[9] * b[6] + a[13] * b[7];
	d[6] = a[2] * b[4] + a[6] * b[5] + a[10] * b[6] + a[14] * b[7];
	d[7] = a[3] * b[4] + a[7] * b[5] + a[11] * b[6] + a[15] * b[7];

	d[8] = a[0] * b[8] + a[4] * b[9] + a[8] * b[10] + a[12] * b[11];
	d[9] = a[1] * b[8] + a[5] * b[9] + a[9] * b[10] + a[13] * b[11];
	d[10] = a[2] * b[8] + a[6] * b[9] + a[10] * b[10] + a[14] * b[11];
	d[11] = a[3] * b[8] + a[7] * b[9] + a[11] * b[10] + a[15] * b[11];

	d[12] = a[0] * b[12] + a[4] * b[13] + a[8] * b[14] + a[12] * b[15];
	d[13] = a[1] * b[12] + a[5] * b[13] + a[9] * b[14] + a[13] * b[15];
	d[14] = a[2] * b[12] + a[6] * b[13] + a[10] * b[14] + a[14] * b[15];
	d[15] = a[3] * b[12] + a[7] * b[13] + a[11] * b[14] + a[15] * b[15];
}

void glm_mat4_mul(mat4 a, const mat4 b){
	float a0 = a[0], a1 = a[1], a2 = a[2], a3 = a[3], a4 = a[4],
	      a5 = a[5], a6 = a[6], a7 = a[7], a8 = a[8], a9 = a[9],
	      a10 = a[10], a11 = a[11], a12 = a[12], a13 = a[13], a14 = a[14], a15 = a[15];

	a[0] = a0 * b[0] + a4 * b[1] + a8 * b[2] + a12 * b[3];
	a[1] = a1 * b[0] + a5 * b[1] + a9 * b[2] + a13 * b[3];
	a[2] = a2 * b[0] + a6 * b[1] + a10 * b[2] + a14 * b[3];
	a[3] = a3 * b[0] + a7 * b[1] + a11 * b[2] + a15 * b[3];

	a[4] = a0 * b[4] + a4 * b[5] + a8 * b[6] + a12 * b[7];
	a[5] = a1 * b[4] + a5 * b[5] + a9 * b[6] + a13 * b[7];
	a[6] = a2 * b[4] + a6 * b[5] + a10 * b[6] + a14 * b[7];
	a[7] = a3 * b[4] + a7 * b[5] + a11 * b[6] + a15 * b[7];

	a[8] = a0 * b[8] + a4 * b[9] + a8 * b[10] + a12 * b[11];
	a[9] = a1 * b[8] + a5 * b[9] + a9 * b[10] + a13 * b[11];
	a[10] = a2 * b[8] + a6 * b[9] + a10 * b[10] + a14 * b[11];
	a[11] = a3 * b[8] + a7 * b[9] + a11 * b[10] + a15 * b[11];

	a[12] = a0 * b[12] + a4 * b[13] + a8 * b[14] + a12 * b[15];
	a[13] = a1 * b[12] + a5 * b[13] + a9 * b[14] + a13 * b[15];
	a[14] = a2 * b[12] + a6 * b[13] + a10 * b[14] + a14 * b[15];
	a[15] = a3 * b[12] + a7 * b[13] + a11 * b[14] + a15 * b[15];
	
}

void glm_mat4_mulN(const mat4* __restrict mat, size_t count, mat4 d){
	if(!mat || !count) return;

	glm_mat4_copy(mat[0], d);

	for(size_t i = 1; i < count; ++i){
		glm_mat4_mul(d, mat[i]);
	}
} //kilka macierzy

void glm_mat4_transto(const mat4 m, mat4 d){
	d[0] = m[0];
	d[1] = m[4];
	d[2] = m[8];
	d[3] = m[12];

	d[4] = m[1];
	d[5] = m[5];
	d[6] = m[9];
	d[7] = m[13];

	d[8] = m[2];
	d[9] = m[6];
	d[10] = m[10];
	d[11] = m[14];

	d[12] = m[3];
	d[13] = m[7];
	d[14] = m[11];
	d[15] = m[15];
}

void glm_mat4_trans(mat4 m){
	float m1 = m[1], m2 = m[2],
	      m3 = m[3], m6 = m[6], m7 = m[7],
	      m11 = m[11];
	m[1] = m[4];
	m[2] = m[8];
	m[3] = m[12];

	m[4] = m1;
	m[6] = m[9];
	m[7] = m[13];

	m[8] = m2;
	m[9] = m6;
	m[11] = m[14];

	m[12] = m3;
	m[13] = m7;
	m[14] = m11;

}

void glm_mat4_mulv(const mat4 m, const vec4 v, vec4 d){
	d[0] = m[0] * v[0] + m[4] * v[1] + m[8] * v[2] + m[12] * v[3];
	d[1] = m[1] * v[0] + m[5] * v[1] + m[9] * v[2] + m[13] * v[3];
	d[2] = m[2] * v[0] + m[6] * v[1] + m[10] * v[2] + m[14] * v[3];
	d[3] = m[3] * v[0] + m[7] * v[1] + m[11] * v[2] + m[15] * v[3];
}

void glm_mat4_mulv3(const mat4 m, vec3 v, float last, vec3 d){
	d[0] = m[0] * v[0] + m[4] * v[1] + m[8] * v[2] + m[12] * last;
	d[1] = m[1] * v[0] + m[5] * v[1] + m[9] * v[2] + m[13] * last;
	d[2] = m[2] * v[0] + m[6] * v[1] + m[10] * v[2] + m[14] * last;
}

void glm_mat4_scaleto(const mat4 m, const float s, mat4 d){
	d[0] = m[0] * s;
	d[1] = m[1] * s;
	d[2] = m[2] * s;
	d[3] = m[3] * s;
	
	d[4] = m[4] * s;
	d[5] = m[5] * s;
	d[6] = m[6] * s;
	d[7] = m[7] * s;
	
	d[8] = m[8] * s;
	d[9] = m[9] * s;
	d[10] = m[10] * s;
	d[11] = m[11] * s;
	
	d[12] = m[12] * s;
	d[13] = m[13] * s;
	d[14] = m[14] * s;
	d[15] = m[15] * s;
}

void glm_mat4_scale(mat4 m, const float s){
	m[0] *= s;
	m[1] *= s;
	m[2] *= s;
	m[3] *= s;
	
	m[4] *= s;
	m[5] *= s;
	m[6] *= s;
	m[7] *= s;
	
	m[8] *= s;
	m[9] *= s;
	m[10] *= s;
	m[11] *= s;
	
	m[12] *= s;
	m[13] *= s;
	m[14] *= s;
	m[15] *= s;
}

float glm_mat4_det(const mat4 m){
	return m[0] * m[5] * m[10] * m[15] +
		m[4] * m[9] * m[14] * m[3] +
		m[8] * m[13] * m[2] * m[7] +
		m[12] * m[1] * m[6] * m[11] -
		(m[0] * m[13] * m[10] * m[7] +
		m[4] * m[1] * m[14] * m[11] + 
		m[8] * m[5] * m[2] * m[15] +
		m[12] * m[9] * m[6] * m[3]);
}

void glm_mat4_invto(const mat4 m, mat4 d){
	d[0] = m[5] * m[10] * m[15] + m[9] * m[14] * m[7] + m[13] * m[6] * m[11] - 
		(m[5] * m[14] * m[11] + m[9] * m[6] * m[15] + m[13] * m[10] * m[7]);
	d[1] = m[4] * m[10] * m[15] + m[8] * m[14] * m[7] + m[12] * m[6] * m[11] - 
		(m[4] * m[14] * m[11] + m[9] * m[6] * m[15] + m[13] * m[10] * m[7]);
	d[2] = m[4] * m[9] * m[15] + m[8] * m[13] * m[7] + m[12] * m[5] * m[11] - 
		(m[4] * m[13] * m[11] + m[8] * m[5] * m[15] + m[12] * m[9] * m[7]);
	d[3] = m[4] * m[9] * m[14] + m[8] * m[13] * m[6] + m[12] * m[5] * m[10] - 
		(m[4] * m[13] * m[10] + m[8] * m[5] * m[14] + m[12] * m[9] * m[6]);

	d[4] = m[1] * m[10] * m[15] + m[9] * m[14] * m[3] + m[13] * m[2] * m[11] - 
		(m[1] * m[14] * m[11] + m[9] * m[2] * m[15] + m[13] * m[10] * m[3]);
	d[5] = m[0] * m[10] * m[15] + m[8] * m[14] * m[3] + m[12] * m[2] * m[11] - 
		(m[0] * m[14] * m[11] + m[8] * m[2] * m[15] + m[12] * m[10] * m[3]);
	d[6] = m[0] * m[9] * m[15] + m[8] * m[13] * m[3] + m[12] * m[1] * m[11] - 
		(m[0] * m[13] * m[11] + m[8] * m[1] * m[15] + m[12] * m[9] * m[3]);
	d[7] = m[0] * m[9] * m[14] + m[8] * m[13] * m[2] + m[12] * m[1] * m[10] - 
		(m[0] * m[13] * m[10] + m[8] * m[1] * m[14] + m[12] * m[9] * m[2]);

	d[8] = m[1] * m[6] * m[15] + m[5] * m[14] * m[3] + m[13] * m[2] * m[7] - 
		(m[1] * m[14] * m[7] + m[5] * m[2] * m[15] + m[13] * m[6] * m[3]);
	d[9] = m[0] * m[6] * m[15] + m[4] * m[13] * m[2] + m[12] * m[6] * m[11] - 
		(m[0] * m[14] * m[7] + m[4] * m[2] * m[15] + m[12] * m[6] * m[3]);
	d[10] = m[0] * m[5] * m[15] + m[4] * m[13] * m[3] + m[12] * m[1] * m[7] - 
		(m[0] * m[13] * m[7] + m[4] * m[1] * m[15] + m[12] * m[5] * m[3]);
	d[11] = m[0] * m[5] * m[14] + m[4] * m[13] * m[2] + m[12] * m[1] * m[6] - 
		(m[0] * m[13] * m[6] + m[4] * m[1] * m[14] + m[12] * m[5] * m[2]);

	d[12] = m[1] * m[6] * m[11] + m[5] * m[10] * m[3] + m[9] * m[2] * m[11] - 
		(m[1] * m[10] * m[7] + m[5] * m[2] * m[11] + m[9] * m[6] * m[3]);
	d[13] = m[0] * m[6] * m[11] + m[4] * m[10] * m[3] + m[8] * m[2] * m[7] - 
		(m[0] * m[10] * m[7] + m[4] * m[2] * m[11] + m[8] * m[6] * m[3]);
	d[14] = m[0] * m[5] * m[11] + m[4] * m[9] * m[3] + m[8] * m[1] * m[6] - 
		(m[0] * m[9] * m[7] + m[4] * m[1] * m[11] + m[8] * m[5] * m[3]);
	d[15] = m[0] * m[5] * m[10] + m[4] * m[9] * m[2] + m[8] * m[1] * m[6] - 
		(m[0] * m[9] * m[6] + m[4] * m[1] * m[10] + m[8] * m[5] * m[2]);
}

void glm_mat4_inv(mat4 m){
	mat4 c;
	glm_mat4_copy(m, c);
	m[0] = c[5] * c[10] * c[15] + c[9] * c[14] * c[7] + c[13] * c[6] * c[11] - 
		(c[5] * c[14] * c[11] + c[9] * c[6] * c[15] + c[13] * c[10] * c[7]);
	m[1] = c[4] * c[10] * c[15] + c[8] * c[14] * c[7] + c[12] * c[6] * c[11] - 
		(c[4] * c[14] * c[11] + c[9] * c[6] * c[15] + c[13] * c[10] * c[7]);
	m[2] = c[4] * c[9] * c[15] + c[8] * c[13] * c[7] + c[12] * c[5] * c[11] - 
		(c[4] * c[13] * c[11] + c[8] * c[5] * c[15] + c[12] * c[9] * c[7]);
	m[3] = c[4] * c[9] * c[14] + c[8] * c[13] * c[6] + c[12] * c[5] * c[10] - 
		(c[4] * c[13] * c[10] + c[8] * c[5] * c[14] + c[12] * c[9] * c[6]);

	m[4] = c[1] * c[10] * c[15] + c[9] * c[14] * c[3] + c[13] * c[2] * c[11] - 
		(c[1] * c[14] * c[11] + c[9] * c[2] * c[15] + c[13] * c[10] * c[3]);
	m[5] = c[0] * c[10] * c[15] + c[8] * c[14] * c[3] + c[12] * c[2] * c[11] - 
		(c[0] * c[14] * c[11] + c[8] * c[2] * c[15] + c[12] * c[10] * c[3]);
	m[6] = c[0] * c[9] * c[15] + c[8] * c[13] * c[3] + c[12] * c[1] * c[11] - 
		(c[0] * c[13] * c[11] + c[8] * c[1] * c[15] + c[12] * c[9] * c[3]);
	m[7] = c[0] * c[9] * c[14] + c[8] * c[13] * c[2] + c[12] * c[1] * c[10] - 
		(c[0] * c[13] * c[10] + c[8] * c[1] * c[14] + c[12] * c[9] * c[2]);

	m[8] = c[1] * c[6] * c[15] + c[5] * c[14] * c[3] + c[13] * c[2] * c[7] - 
		(c[1] * c[14] * c[7] + c[5] * c[2] * c[15] + c[13] * c[6] * c[3]);
	m[9] = c[0] * c[6] * c[15] + c[4] * c[13] * c[2] + c[12] * c[6] * c[11] - 
		(c[0] * c[14] * c[7] + c[4] * c[2] * c[15] + c[12] * c[6] * c[3]);
	m[10] = c[0] * c[5] * c[15] + c[4] * c[13] * c[3] + c[12] * c[1] * c[7] - 
		(c[0] * c[13] * c[7] + c[4] * c[1] * c[15] + c[12] * c[5] * c[3]);
	m[11] = c[0] * c[5] * c[14] + c[4] * c[13] * c[2] + c[12] * c[1] * c[6] - 
		(c[0] * c[13] * c[6] + c[4] * c[1] * c[14] + c[12] * c[5] * c[2]);

	m[12] = c[1] * c[6] * c[11] + c[5] * c[10] * c[3] + c[9] * c[2] * c[11] - 
		(c[1] * c[10] * c[7] + c[5] * c[2] * c[11] + c[9] * c[6] * c[3]);
	m[13] = c[0] * c[6] * c[11] + c[4] * c[10] * c[3] + c[8] * c[2] * c[7] - 
		(c[0] * c[10] * c[7] + c[4] * c[2] * c[11] + c[8] * c[6] * c[3]);
	m[14] = c[0] * c[5] * c[11] + c[4] * c[9] * c[3] + c[8] * c[1] * c[6] - 
		(c[0] * c[9] * c[7] + c[4] * c[1] * c[11] + c[8] * c[5] * c[3]);
	m[15] = c[0] * c[5] * c[10] + c[4] * c[9] * c[2] + c[8] * c[1] * c[6] - 
		(c[0] * c[9] * c[6] + c[4] * c[1] * c[10] + c[8] * c[5] * c[2]);
}

float glm_mat4_trace(const mat4 m){
	return m[0] + m[5] + m[10] + m[15];
}

float glm_mat4_trace3(const mat4 m){
	return m[0] + m[5] + m[10];
} //3

void glm_mat4_quat(const mat4 m, vec4 d){
	float t = glm_mat4_trace3(m);

	if(t > 0.f){
		float s = 2 * sqrtf(t + 1.f);
		d[3] = s * .25f;
		d[0] = (m[6] - m[9]) / s;
		d[1] = (m[8] - m[2]) / s;
		d[2] = (m[1] - m[4]) / s;
	} else if(m[0] > m[5] && m[0] > m[10]){
		float s = 2 * sqrtf(1.f - m[5] - m[10] + m[0]);
		d[3] = (m[6] - m[9]) / s;
		d[0] = s * .25f;
		d[1] = (m[4] + m[1]) / s;
		d[2] = (m[8] + m[2]) / s;
	} else if(m[5] > m[10]){
		float s = 2 * sqrtf(1.f - m[0] - m[10] + m[5]);
		d[3] = (m[8] - m[2]) / s;
		d[0] = (m[4] + m[1]) / s;
		d[1] = s * .25f;
		d[2] = (m[9] + m[6]) / s;
	} else {
		float s = 2 * sqrtf(1.f - m[0] - m[5] + m[10]);
		d[3] = (m[1] - m[4]) / s;
		d[0] = (m[8] - m[2]) / s;
		d[1] = (m[9] - m[6]) / s;
		d[2] = s * .25f;
	}
}

void glm_mat4_swap_collto(const mat4 m, uint8_t from, uint8_t to, mat4 d){
	if(from == to) return;
	from *= 4;
	if(from > 12 ) return;
	to *= 4;
	if(to > 12) return;

	glm_mat4_copy(m, d);
	d[to] = m[from];
	d[to + 1] = m[from + 1];
	d[to + 2] = m[from + 2];
	d[to + 3] = m[from + 3];

	d[from] = m[to];
	d[from + 1] = m[to + 1];
	d[from + 2] = m[to + 2];
	d[from + 3] = m[to + 3];
}

void glm_mat4_swap_coll(mat4 m, uint8_t from, uint8_t to){
		if(from == to) return;
	from *= 4;
	if(from > 12 ) return;
	to *= 4;
	if(to > 12) return;

	float m1 = m[to], m2 = m[to + 1], m3 = m[to + 2], m4 = m[to + 3];
	m[to] = m[from];
	m[to + 1] = m[from + 1];
	m[to + 2] = m[from + 2];
	m[to + 3] = m[from + 3];

	m[from] = m1;
	m[from + 1] = m2;
	m[from + 2] = m3;
	m[from + 3] = m4;
}

void glm_mat4_swap_rowto(const mat4 m, uint8_t from, uint8_t to, mat4 d){
	if(from == to) return;
	if(from > 3 ) return;
	if(to > 3) return;

	size_t t2 = to + 4, t3 = to + 8, t4 = to + 12;
	size_t f2 = from + 4, f3 = from + 8, f4 = from + 12;

	glm_mat4_copy(m, d);
	d[to] = m[from];
	d[t2] = m[f2];
	d[t3] = m[f3];
	d[t4] = m[f4];

	d[from] = m[to];
	d[f2] = m[t2];
	d[f3] = m[t3];
	d[f4] = m[t4];
}

void glm_mat4_swap_row(mat4 m, uint8_t from, uint8_t to){
	if(from == to) return;
	if(from > 3 ) return;
	if(to > 3) return;

	size_t t2 = to + 4, t3 = to + 8, t4 = to + 12;
	size_t f2 = from + 4, f3 = from + 8, f4 = from + 12;
	float m1 = m[to], m2 = m[t2], m3 = m[t3], m4 = m[t4];
	m[to] = m[from];
	m[t2] = m[f2];
	m[t3] = m[f3];
	m[t4] = m[f4];

	m[from] = m1;
	m[f2] = m2;
	m[f3] = m3;
	m[f4] = m4;
}

float glm_mat4_rmc(const vec4 r, const mat4 m, const vec4 c){
	vec4 tmp;
	glm_mat4_mulv(m, r, tmp);
	return glm_vec4_dot(tmp, c);
}

void glm_mat4_transform(float sx, float sy, float rot, float tx, float ty, mat4 d){
	glm_mat4_identity(d);
	float c = cosf(rot);
	float s = sinf(rot);
	bool sign = signbit(rot);
	d[0] = sx * c;
	d[1] = !sign ? s : -s;
	d[4] = sign ? s : -s;
	d[5] = sy * c;
	d[8] = tx;
	d[9] = ty;
}

void glm_mat4x2(const float* __restrict v, mat4x2 d){
	if(!v){
		d[0] = d[1] = d[2] = d[3] = d[4] =
		 d[5] = d[6] = d[7] = 0.f;
		 return;
	}

	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
	d[3] = v[3];
	
	d[4] = v[4];
	d[5] = v[5];
	d[6] = v[6];
	d[7] = v[7];
}

void glm_mat4x2_copy(const mat4x2 m, mat4x2 d){
	d[0] = m[0];
	d[1] = m[1];
	d[2] = m[2];
	d[3] = m[3];
	
	d[4] = m[4];
	d[5] = m[5];
	d[6] = m[6];
	d[7] = m[7];
}

void glm_mat4x2_zero(mat4x2 d){
	d[0] = d[1] = d[2] = d[3] = d[4] =
		d[5] = d[6] = d[7] = 0.f;
}

void glm_mat4x2_mul(const mat4x2 a, const mat2x4 b, mat2 d){
	d[0] = a[0] * b[0] + a[2] * b[1] + a[4] * b[2] + a[6] * b[3];
	d[1] = a[1] * b[0] + a[3] * b[1] + a[5] * b[2] + a[7] * b[3];

	d[3] = a[0] * b[4] + a[2] * b[5] + a[4] * b[6] + a[6] * b[7];
	d[4] = a[1] * b[4] + a[3] * b[5] + a[5] * b[6] + a[7] * b[7];
}

void glm_mat4x2_mulv(const mat4x2 a, const vec4 b, vec2 d){
	d[0] = a[0] * b[0] + a[2] * b[1] + a[4] * b[2] + a[6] * b[3];
	d[1] = a[1] * b[0] + a[3] * b[1] + a[5] * b[2] + a[7] * b[3];
}

void glm_mat4x2_trans(const mat4x2 m, mat2x4 d){
	d[0] = m[0];
	d[1] = m[2];
	d[2] = m[4];
	d[3] = m[6];

	d[4] = m[1];
	d[5] = m[3];
	d[6] = m[5];
	d[7] = m[7];
}

void glm_mat4x2_scale(mat4x2 d, const float s){
	d[0] *= s;
	d[1] *= s;
	d[2] *= s;
	d[3] *= s;
	d[4] *= s;
	d[5] *= s;
	d[6] *= s;
	d[7] *= s;
}

void glm_mat4x2_scaleto(const mat4x2 m, const float s, mat4x2 d){
	d[0] = m[0] * s;
	d[1] = m[1] * s;
	d[2] = m[2] * s;
	d[3] = m[3] * s;
	d[4] = m[4] * s;
	d[5] = m[5] * s;
	d[6] = m[6] * s;
	d[7] = m[7] * s;
}

void glm_mat4x3(const float* __restrict v, mat4x3 d){
	if(!v) {
		d[0] = d[1] = d[2] = d[3] = d[4] =
			d[5] = d[6] = d[7] = d[8] = d[9] = 
			d[10] = d[11] = 0.f;
		return;
	}

	d[0] = v[0];
	d[1] = v[1];
	d[2] = v[2];
	d[3] = v[3];
	d[4] = v[4];
	d[5] = v[5];
	d[6] = v[6];
	d[7] = v[7];	
	d[8] = v[8];
	d[9] = v[9];
	d[10] = v[10];
	d[11] = v[11];
}

void glm_mat4x3_copy(const mat4x3 m, mat4x3 d){
	d[0] = m[0];
	d[1] = m[1];
	d[2] = m[2];
	d[3] = m[3];
	d[4] = m[4];
	d[5] = m[5];
	d[6] = m[6];
	d[7] = m[7];	
	d[8] = m[8];
	d[9] = m[9];
	d[10] = m[10];
	d[11] = m[11];
}

void glm_mat4x3_zero(mat4x3 d){
	d[0] = d[1] = d[2] = d[3] = d[4] =
		d[5] = d[6] = d[7] = d[8] = d[9] = 
		d[10] = d[11] = 0.f;
}

void glm_mat4x3_mul(const mat4x3 a, const mat3x4 b, mat3 d){
	d[0] = a[0] * b[0] + a[3] * b[1] + a[6] * b[2] + a[9] * b[3];
	d[1] = a[1] * b[0] + a[4] * b[1] + a[7] * b[2] + a[10] * b[3];
	d[2] = a[2] * b[0] + a[5] * b[1] + a[8] * b[2] + a[11] * b[3];

	d[3] = a[0] * b[4] + a[3] * b[5] + a[6] * b[6] + a[9] * b[7];
	d[4] = a[1] * b[4] + a[4] * b[5] + a[7] * b[6] + a[10] * b[7];
	d[5] = a[2] * b[4] + a[5] * b[5] + a[8] * b[6] + a[11] * b[7];

	d[6] = a[0] * b[8] + a[3] * b[9] + a[6] * b[10] + a[9] * b[11];
	d[7] = a[1] * b[8] + a[4] * b[9] + a[7] * b[10] + a[10] * b[11];
	d[8] = a[2] * b[8] + a[5] * b[9] + a[8] * b[10] + a[11] * b[11];

}

void glm_mat4x3_mulv(const mat4x3 a, const vec4 b, vec3 d){
	d[0] = a[0] * b[0] + a[3] * b[1] + a[6] * b[2] + a[9] * b[3];
	d[1] = a[1] * b[0] + a[4] * b[1] + a[7] * b[2] + a[10] * b[3];
	d[2] = a[2] * b[0] + a[5] * b[1] + a[8] * b[2] + a[11] * b[3];
}

void glm_mat4x3_trans(const mat4x3 m, mat3x4 d){
	d[0] = m[0];
	d[1] = m[3];
	d[2] = m[6];
	d[3] = m[9];

	d[4] = m[1];
	d[5] = m[4];
	d[6] = m[7];
	d[7] = m[10];
	
	d[8] = m[2];
	d[9] = m[5];
	d[10] = m[8];
	d[11] = m[11];
}

void glm_mat4x3_scale(mat4x3 d, const float s){
	d[0] *= s;
	d[1] *= s;
	d[2] *= s;
	d[3] *= s;
	d[4] *= s;
	d[5] *= s;
	d[6] *= s;
	d[7] *= s;
	d[8] *= s;
	d[9] *= s;
	d[10] *= s;
	d[11] *= s;
}

void glm_mat4x3_scaleto(const mat4x3 m, const float s, mat4x3 d){
	d[0] = m[0] * s;
	d[1] = m[1] * s;
	d[2] = m[2] * s;
	d[3] = m[3] * s;
	d[4] = m[4] * s;
	d[5] = m[5] * s;
	d[6] = m[6] * s;
	d[7] = m[7] * s;
	d[8] = m[8] * s;
	d[9] = m[9] * s;
	d[10] = m[10] * s;
	d[11] = m[11] * s;
}

void glm_frustum(float left, float right, float bottom,
	 float top, float near, float far, mat4 d){

	float diffRL = right - left;
	float diffTB = top - bottom;
	float diffFN = far - near;
	float mul2N = 2 * near;
	
	d[0] = (mul2N) / diffRL;
	d[1] = d[2] = d[3] = d[4] = 0.f;
	d[5] = (mul2N) / diffTB;
	d[6] = d[7] = 0.f;
	d[8] = (right + left) / diffRL;
	d[9] = (top + bottom) / diffTB;
	d[10] = -(far + near) / diffFN;
	d[11] = -1.f;
	d[12] = d[13] = 0.f;
	d[14] = -(mul2N * far) / diffFN; 
	d[15] = 0.f;
}

void glm_ortho(float left, float right, float bottom,
	 float top, float near, float far, mat4 d){
	float diffRL = right - left;
	float diffTB = top - bottom;
	float diffFN = far - near;
	
	
	d[0] = 2.f / diffRL;
	d[1] = d[2] = d[3] = d[4] = 0.f;
	d[5] = 2.f / diffTB;
	d[6] = d[7] = d[8] = d[9] = 0.f;
	d[10] = -2.f / diffFN;
	d[11] = 0.f;
	d[12] = -(right + left) / diffRL;
	d[13] = -(top + bottom) / diffTB;
	d[14] = -(far + near) / diffFN;
	d[15] = 1.f;
}

void glm_perspective(float fovy, float aspect, float near, float far, mat4 d){
	float tangens = tanf(fovy / 2.f);
	float diffFN = far - near;

	d[0] = 1.f / (aspect * tangens);
	d[1] = d[2] = d[3] = d[4] = 0.f;
	d[5] = 1.f / tangens;
	d[6] = d[7] = d[8] = d[9] = 0.f;
	d[10] = -(far + near) / diffFN;
	d[11] = -1.f;
	d[12] = d[13] = 0.f;
	d[14] = -(2 * far * near) / diffFN;
	d[15] = 0.f;
}

void glm_lookat(const vec3 eye, const vec3 center, const vec3 up, mat4 d){
	vec3 z;
	glm_vec3_subto(eye, center, z);
	glm_vec3_norm(z);

	vec3 x;
	glm_vec3_cross(up, z, x);
	glm_vec3_norm(x);

	vec3 y;
	glm_vec3_cross(z, x, y);

	d[0] = x[0];
	d[1] = y[0];
	d[2] = z[0];
	d[3] = 0.f;

	d[4] = x[1];
	d[5] = y[1];
	d[6] = z[1];
	d[7] = 0.f;

	d[8] = x[2];
	d[9] = y[2];
	d[10] = z[2];
	d[11] = 0.f;

	d[12] = -glm_vec3_dot(x, eye);
	d[13] = -glm_vec3_dot(y, eye);
	d[14] = -glm_vec3_dot(z, eye);
	d[15] = 1.f;
}


void glm_translate2d(mat3 m, vec2 v){
	m[6] = m[0] * v[0] + m[3] * v[1] + m[6];
	m[7] = m[1] * v[0] + m[4] * v[1] + m[7];
	m[8] = m[2] * v[0] + m[5] * v[1] + m[8];
}

void glm_translate2d_to(const mat3 m, vec2 v, mat3 d){
	glm_mat3_copy(m, d);
	d[6] = m[0] * v[0] + m[3] * v[1] + m[6];
	d[7] = m[1] * v[0] + m[4] * v[1] + m[7];
	d[8] = m[2] * v[0] + m[5] * v[1] + m[8];
}

void glm_translate2d_make(mat3 m, vec2 v){
	glm_mat3_identity(m);
	m[6] = v[0];
	m[7] = v[1];
}

void glm_scale2d(mat3 m, vec2 v){
	m[0] *= v[0];
	m[1] *= v[0];
	m[2] *= v[0];

	m[3] *= v[1];
	m[4] *= v[1];
	m[5] *= v[1];
}

void glm_scale2d_to(const mat3 m, vec2 v, mat3 d){
	d[0] = m[0] * v[0];
	d[1] = m[1] * v[0];
	d[2] = m[2] * v[0];
	d[3] = m[3] * v[1];
	d[4] = m[4] * v[1];
	d[5] = m[5] * v[1];

	d[6] = m[6];
	d[7] = m[7];
	d[8] = m[8];
}

void glm_scale2d_make(mat3 m, vec2 v){
	glm_mat3_identity(m);
	m[0] = v[0];
	m[4] = v[4];
}

void glm_rotate2d(mat3 m, float angle){
	float s = sinf(angle);
	float c = cosf(angle);

	float m0 = m[0], m1 = m[1], m2 = m[2],
	      m3 = m[3], m4 = m[4], m5 = m[5];

	m[0] = m0 * c + m3 * s;
	m[1] = m1 * c + m4 * s;
	m[2] = m2 * c + m5 * s;

	m[3] = m0 * -s + m3 * c;
	m[4] = m1 * -s + m4 * c;
	m[5] = m2 * -s + m5 * c;
}

void glm_rotate2d_to(const mat3 m, float angle, mat3 d){
	float s = sinf(angle);
	float c = cosf(angle);

	d[0] = m[0] * c + m[3] * s;
	d[1] = m[1] * c + m[4] * s;
	d[2] = m[2] * c + m[5] * s;

	d[3] = m[0] * -s + m[3] * c;
	d[4] = m[1] * -s + m[4] * c;
	d[5] = m[2] * -s + m[5] * c;

}

void glm_rotate2d_make(mat3 m, float angle){
	float s = sinf(angle);
	float c = cosf(angle);

	
	m[0] = c;
	m[1] = s;
	m[2] = 0.f;

	m[3] = -s;
	m[4] = c;
	m[5] = 0.f;

	m[6] = m[7] = m[8] = 0.f;
}


void glm_translate(mat4 m, const vec3 v){
	m[12] += m[0] * v[0] + m[4] * v[1] + m[8] * v[2];
	m[13] += m[1] * v[0] + m[5] * v[1] + m[9] * v[2];
	m[14] += m[2] * v[0] + m[6] * v[1] + m[10] * v[2];
	m[15] += m[3] * v[0] + m[7] * v[1] + m[11] * v[2];
}

void glm_translate_to(const mat4 m, const vec3 v, mat4 d){
	glm_mat4_copy(m, d);
	glm_translate(d, v);
}

void glm_translate_make(mat4 m, const vec3 v){
	glm_mat4_identity(m);
	m[12] = v[0];
	m[13] = v[1];
	m[14] = v[2];
}

void glm_scale(mat4 m, const vec3 v){
	m[0] *= v[0];
	m[1] *= v[0];
	m[2] *= v[0];
	m[3] *= v[0];

	m[4] *= v[1];
	m[5] *= v[1];
	m[6] *= v[1];
	m[7] *= v[1];

	m[8] *= v[2];
	m[9] *= v[2];
	m[10] *= v[2];
	m[11] *= v[2];
}

void glm_scale_to(const mat4 m, const vec3 v, mat4 d){
	glm_mat4_copy(m, d);
	glm_scale(d, v);
}

void glm_scale_make(mat4 m, const vec3 v){
	glm_mat4_identity(m);
	m[0] = v[0];
	m[5] = v[1];
	m[10] = v[2];
}

void glm_rotate_to(const mat4 m, float angle, const vec3 axis, mat4 d){
	glm_mat4_copy(m, d);
	glm_rotate(d, angle, axis);
}

void glm_rotate(mat4 m, float angle, const vec3 axis){
	vec3 axisn;
	glm_vec3_normto(axis, axisn);

	float ax = angle * axisn[0], ay = angle * axisn[1],
	      az = angle * axisn[2];

	float cx = cosf(ax);
	float sx = sinf(ax);
	
	float cy = cosf(ay);
	float sy = sinf(ay);

	float cz = cosf(az);
	float sz = sinf(az);

	float msxsy = sx * sy;
	float mcysx = cy * sx;

	mat4 rot;
	rot[0] = cy * cz + (msxsy * sz);
	rot[1] = cx * sz;
	rot[2] = -sy * cz + (mcysx * sz);
	rot[3] = 0.f;

	rot[4] = cy * -sz + (msxsy * cz);
	rot[5] = cx * cz;
	rot[6] = sy * sz + (mcysx * cz);
	rot[7] = 0.f;

	rot[8] = sy * cx;
	rot[9] = -sx;
	rot[10] = cx * cy;
	rot[11] = 0.f;

	rot[12] = rot[13] = rot[14] = 0.f;
	rot[15] = 1.f;

	glm_mat4_mul(m, rot);
}

void glm_rotate_make(mat4 m, float angle, const vec3 axis){
	vec3 axisn;
	glm_vec3_normto(axis, axisn);

	float ax = angle * axisn[0], ay = angle * axisn[1],
	      az = angle * axisn[2];

	float cx = cosf(ax);
	float sx = sinf(ax);
	
	float cy = cosf(ay);
	float sy = sinf(ay);

	float cz = cosf(az);
	float sz = sinf(az);

	float msxsy = sx * sy;
	float mcysx = cy * sx;

	m[0] = cy * cz + (msxsy * sz);
	m[1] = cx * sz;
	m[2] = -sy * cz + (mcysx * sz);
	m[3] = 0.f;

	m[4] = cy * -sz + (msxsy * cz);
	m[5] = cx * cz;
	m[6] = sy * sz + (mcysx * cz);
	m[7] = 0.f;

	m[8] = sy * cx;
	m[9] = -sx;
	m[10] = cx * cy;
	m[11] = 0.f;

	m[12] = m[13] = m[14] = 0.f;
	m[15] = 1.f;
}


float glm_rad(float deg){
	return deg * (M_PI / 180.f);
}

float glm_deg(float rad){
	return rad * (180.f / M_PI);
}


