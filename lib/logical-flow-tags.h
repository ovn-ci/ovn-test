/*
 * Copyright (c) 2026, Red Hat, Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at:
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef LOGICAL_FLOW_TAGS_H
#define LOGICAL_FLOW_TAGS_H 1

#include <inttypes.h>
#include <stdbool.h>

struct ds;
struct sbrec_logical_flow;
struct smap;

/* Tags stored into SB.Logical_Flow.tags:<tag> by northd when flows
 * are synced. */
#define MATCH_INPORT_FMT  "__inport == %"PRIu32
#define MATCH_OUTPORT_FMT "__outport == %"PRIu32
#define SET_INPORT_FMT    "__inport = %"PRIu32
#define SET_OUTPORT_FMT   "__outport = %"PRIu32

/* Supply an argument for a port format and record its tag in TAG.
 * Use match tags for required comparisons only.  Use distinct
 * tags for multiple port operands in one formatter call.
 *
 * The 'TAG' variable must be passed along to ovn_lflow_create()
 * as an WITH_TAG_*() argument.  We currently try to partially
 * enforce that by letting the compiler warn us if the 'TAG'
 * variable is written but never read.
 */
#define MATCH_PORT_ARG(OP, TAG) \
    ((TAG) = (OP)->tunnel_key, (OP)->tunnel_key)
#define SET_PORT_ARG(OP, TAG) MATCH_PORT_ARG(OP, TAG)

enum ovn_lflow_tag_type {
    LFLOW_TAG_INPORT_KEY,
    LFLOW_TAG_OUTPORT_KEY,
    LFLOW_TAG_INPORT_SET_KEY,
    LFLOW_TAG_OUTPORT_SET_KEY,
    LFLOW_TAG_MAX,
};

struct ovn_lflow_tags {
    char *io_port;
    uint32_t keys[LFLOW_TAG_MAX];
};

struct ovn_lflow_tags ovn_lflow_tags_init(const struct smap *tags);
struct ovn_lflow_tags ovn_lflow_tags_init_keys(const struct smap *tags);
struct ovn_lflow_tags ovn_lflow_tags_clone(const struct ovn_lflow_tags *);
bool ovn_lflow_tags_equal(const struct ovn_lflow_tags *,
                          const struct ovn_lflow_tags *);
uint32_t ovn_lflow_tags_key_get(const struct ovn_lflow_tags *,
                                enum ovn_lflow_tag_type);
void ovn_lflow_tags_store(const struct ovn_lflow_tags *tags, struct smap *m);
void ovn_lflow_tags_sync(const struct ovn_lflow_tags *,
                         const struct sbrec_logical_flow *);
/* One tagged operand in the original match or action string. */
struct ovn_lflow_port_key_span {
    const char *start;  /* Start of the numeric port field name. */
    uint32_t key;       /* Datapath-relative port key. */
    uint8_t prefix_len; /* Bytes before the key literal. */
    uint8_t len;        /* Bytes in the entire operand. */
};

/* Used for expanding raw port key matches/actions into human readable
 * port names. */
struct ovn_lflow_port_key_spans {
    struct ovn_lflow_port_key_span spans[2]; /* Ordered by text position. */
};

struct ovn_lflow_port_key_spans ovn_lflow_tags_find_port_key_spans(
    const char *text, bool is_text_action, const struct ovn_lflow_tags *);
void ovn_lflow_tags_put_port_key_spans(
    struct ds *, const char *text, const struct ovn_lflow_port_key_spans *,
    const char *(*lookup_port_by_key)(const void *arg, uint32_t key),
    const void *lookup_arg);
bool ovn_lflow_tags_validate(const struct ovn_lflow_tags *,
                             const char *match,
                             const char *actions);
void ovn_lflow_tags_destroy(struct ovn_lflow_tags *);

#endif /* LOGICAL_FLOW_TAGS_H */
