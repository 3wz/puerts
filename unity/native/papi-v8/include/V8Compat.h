/*
 * Tencent is pleased to support the open source community by making Puerts available.
 * Copyright (C) 2020 Tencent.  All rights reserved.
 * Puerts is licensed under the BSD 3-Clause License, except for the third-party components listed in the file 'LICENSE' which may
 * be subject to their corresponding license terms. This file is subject to the terms and conditions defined in file 'LICENSE',
 * which is part of this source code package.
 */

#pragma once

#include "v8.h"

// V8 14 removed Context::GetIsolate() (embedders should use the current isolate)
// and added a mandatory EmbedderDataTypeTag argument to aligned internal field
// accessors. Keep the older V8 builds on their existing path.
#if V8_MAJOR_VERSION >= 14
#define PUERTS_CONTEXT_ISOLATE(context) (v8::Isolate::GetCurrent())
#define PUERTS_EMBEDDER_DATA_TAG , v8::kEmbedderDataTypeTagDefault
#define PUERTS_UTF8_LENGTH(str, isolate) ((str)->Utf8LengthV2(isolate))
#define PUERTS_WRITE_UTF8(str, isolate, buf, size) ((str)->WriteUtf8V2(isolate, buf, size))
#define PUERTS_WRITE_UTF16(str, isolate, buf, size) ((str)->WriteV2(isolate, 0, static_cast<uint32_t>(size), buf))
#else
#define PUERTS_CONTEXT_ISOLATE(context) ((context)->GetIsolate())
#define PUERTS_EMBEDDER_DATA_TAG
#define PUERTS_UTF8_LENGTH(str, isolate) ((str)->Utf8Length(isolate))
#define PUERTS_WRITE_UTF8(str, isolate, buf, size) ((str)->WriteUtf8(isolate, buf, size))
#define PUERTS_WRITE_UTF16(str, isolate, buf, size) ((str)->Write(isolate, buf, 0, size))
#endif
