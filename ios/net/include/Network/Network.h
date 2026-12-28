// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// What bridges/net uses of the Network framework, declared after Apple's documentation, so that it is built with no SDK.
#include <Security/Security.h>
#include <dispatch/dispatch.h>
#include <objc/NSObject.h>

#define NW_KIND(name) @protocol OS_##name <NSObject> @end typedef NSObject<OS_##name> *name##_t
#define NW_NEW __attribute__((ns_returns_retained))
NW_KIND(nw_connection); NW_KIND(nw_content_context); NW_KIND(nw_endpoint); NW_KIND(nw_error); NW_KIND(nw_framer); NW_KIND(nw_parameters);
NW_KIND(nw_path); NW_KIND(nw_path_monitor); NW_KIND(nw_privacy_context); NW_KIND(nw_protocol_definition); NW_KIND(nw_protocol_metadata);
NW_KIND(nw_protocol_options); NW_KIND(nw_protocol_stack); NW_KIND(nw_proxy_config);
typedef nw_protocol_metadata_t nw_framer_message_t;
typedef enum { nw_connection_state_invalid, nw_connection_state_waiting, nw_connection_state_preparing, nw_connection_state_ready, nw_connection_state_failed, nw_connection_state_cancelled } nw_connection_state_t;
typedef enum { nw_error_domain_invalid, nw_error_domain_posix, nw_error_domain_dns, nw_error_domain_tls } nw_error_domain_t;
typedef enum { nw_endpoint_type_invalid, nw_endpoint_type_address, nw_endpoint_type_host, nw_endpoint_type_bonjour_service } nw_endpoint_type_t;
typedef enum { nw_path_status_invalid, nw_path_status_satisfied, nw_path_status_unsatisfied, nw_path_status_satisfiable } nw_path_status_t;
typedef enum { nw_framer_start_result_ready = 1, nw_framer_start_result_will_mark_ready } nw_framer_start_result_t;
typedef void (^nw_parameters_configure_protocol_block_t)(nw_protocol_options_t options);
typedef void (^nw_connection_receive_completion_t)(dispatch_data_t data, nw_content_context_t context, bool complete, nw_error_t error);

#ifdef __cplusplus
extern "C" {
#endif
extern const nw_parameters_configure_protocol_block_t _nw_parameters_configure_protocol_disable;
extern const nw_content_context_t _nw_content_context_default_message;
#define NW_PARAMETERS_DISABLE_PROTOCOL (_nw_parameters_configure_protocol_disable)
#define NW_CONNECTION_DEFAULT_MESSAGE_CONTEXT (_nw_content_context_default_message)
#define NW_FRAMER_CREATE_FLAGS_DEFAULT 0

NW_NEW nw_connection_t nw_connection_create(nw_endpoint_t endpoint, nw_parameters_t parameters);
void nw_connection_set_queue(nw_connection_t c, dispatch_queue_t queue);
void nw_connection_set_state_changed_handler(nw_connection_t c, void (^handler)(nw_connection_state_t state, nw_error_t error));
void nw_connection_start(nw_connection_t c);
void nw_connection_cancel(nw_connection_t c);
void nw_connection_receive(nw_connection_t c, uint32_t least, uint32_t most, nw_connection_receive_completion_t done);
void nw_connection_send(nw_connection_t c, dispatch_data_t data, nw_content_context_t context, bool complete, void (^done)(nw_error_t error));
NW_NEW nw_path_t nw_connection_copy_current_path(nw_connection_t c);
NW_NEW nw_protocol_metadata_t nw_connection_copy_protocol_metadata(nw_connection_t c, nw_protocol_definition_t definition);

NW_NEW nw_endpoint_t nw_endpoint_create_host(const char *name, const char *port);
nw_endpoint_type_t nw_endpoint_get_type(nw_endpoint_t e);
char *nw_endpoint_copy_address_string(nw_endpoint_t e);
uint16_t nw_endpoint_get_port(nw_endpoint_t e);

nw_error_domain_t nw_error_get_error_domain(nw_error_t e);
int nw_error_get_error_code(nw_error_t e);

NW_NEW nw_parameters_t nw_parameters_create_secure_tcp(nw_parameters_configure_protocol_block_t tls, nw_parameters_configure_protocol_block_t tcp);
void nw_parameters_set_prefer_no_proxy(nw_parameters_t p, bool on);
void nw_parameters_set_privacy_context(nw_parameters_t p, nw_privacy_context_t c);
NW_NEW nw_protocol_stack_t nw_parameters_copy_default_protocol_stack(nw_parameters_t p);
void nw_protocol_stack_prepend_application_protocol(nw_protocol_stack_t s, nw_protocol_options_t o);
void nw_tcp_options_set_no_delay(nw_protocol_options_t o, bool on);

NW_NEW nw_privacy_context_t nw_privacy_context_create(const char *description);
void nw_privacy_context_add_proxy(nw_privacy_context_t c, nw_proxy_config_t proxy);
NW_NEW nw_proxy_config_t nw_proxy_config_create_socksv5(nw_endpoint_t proxy);

NW_NEW nw_protocol_options_t nw_tls_create_options(void);
NW_NEW sec_protocol_options_t nw_tls_copy_sec_protocol_options(nw_protocol_options_t o);
NW_NEW sec_protocol_metadata_t nw_tls_copy_sec_protocol_metadata(nw_protocol_metadata_t m);
NW_NEW nw_protocol_definition_t nw_protocol_copy_tls_definition(void);

NW_NEW nw_protocol_definition_t nw_framer_create_definition(const char *name, uint32_t flags, nw_framer_start_result_t (^start)(nw_framer_t framer));
NW_NEW nw_protocol_options_t nw_framer_create_options(nw_protocol_definition_t definition);
void nw_framer_set_input_handler(nw_framer_t f, size_t (^handler)(nw_framer_t framer));
void nw_framer_set_output_handler(nw_framer_t f, void (^handler)(nw_framer_t framer, nw_framer_message_t message, size_t length, bool complete));
bool nw_framer_parse_input(nw_framer_t f, size_t least, size_t most, uint8_t *copy, __attribute__((noescape)) size_t (^parse)(uint8_t *data, size_t length, bool complete));
void nw_framer_write_output(nw_framer_t f, const uint8_t *data, size_t length);
bool nw_framer_pass_through_input(nw_framer_t f);
bool nw_framer_pass_through_output(nw_framer_t f);
void nw_framer_mark_ready(nw_framer_t f);
void nw_framer_mark_failed_with_error(nw_framer_t f, int error);

NW_NEW nw_endpoint_t nw_path_copy_effective_local_endpoint(nw_path_t p);
NW_NEW nw_endpoint_t nw_path_copy_effective_remote_endpoint(nw_path_t p);
nw_path_status_t nw_path_get_status(nw_path_t p);
NW_NEW nw_path_monitor_t nw_path_monitor_create(void);
void nw_path_monitor_set_queue(nw_path_monitor_t m, dispatch_queue_t queue);
void nw_path_monitor_set_update_handler(nw_path_monitor_t m, void (^handler)(nw_path_t path));
void nw_path_monitor_start(nw_path_monitor_t m);
void nw_path_monitor_cancel(nw_path_monitor_t m);
#ifdef __cplusplus
}
#endif
