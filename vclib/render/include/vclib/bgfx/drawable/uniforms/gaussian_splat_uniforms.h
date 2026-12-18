
// VCLib - Visual Computing Library
// Copyright (C) 2021-2026 Visual Computing Lab, ISTI - CNR.
//
// This Source Code Form is subject to the terms of the Mozilla Public License,
// v. 2.0. If a copy of the MPL was not distributed with this file, You can
// obtain one at https://mozilla.org/MPL/2.0/.

#ifndef VCL_BGFX_DRAWABLE_UNIFORMS_GAUSSIAN_SPLAT_UNIFORMS_H
#define VCL_BGFX_DRAWABLE_UNIFORMS_GAUSSIAN_SPLAT_UNIFORMS_H

#include <vclib/bgfx/static_uniform.h>
#include <vclib/algorithms/mesh/stat/gaussian_splat.h>

#include <bgfx/bgfx.h>

namespace vcl {

/**
 * @brief The GaussianSplatUniforms class is responsible for managing the shader
 * uniforms related to a gaussian splat.
 *
 * It provides a static interface to set the uniform data based on the current
 * gaussian splat data and to bind the uniforms to the shader programs.
 */
class GaussianSplatUniforms
{
    static inline std::array<float, 4> sSHDegreeAndCoeffsCount = {
        0.0, // sh degree
        3.0, // sh coeffs count
        0.0,
        0.0};

    static inline StaticUniform sSHDegreeAndCoeffsCountUniform {
        "u_shDegreeAndCoeffsCount",
        bgfx::UniformType::Vec4};

public:
    GaussianSplatUniforms() = delete;

    /**
     * @brief set gaussian splat
     * @param gaussian splat
     */
    template<MeshConcept MeshType>
    static void set(const MeshType& m)
    {
        if constexpr (HasGaussianSplat<MeshType>) {
            sSHDegreeAndCoeffsCount = {
                vertexGaussianSplatSHDegree(m),
                vertexGaussianSplatSHCoeffsCount(m),
                0.0,
                0.0
            };
        }
    }

    static void bind()
    {
        sSHDegreeAndCoeffsCountUniform.bind(&sSHDegreeAndCoeffsCount);
    }
};

} // namespace vcl

#endif // VCL_BGFX_DRAWABLE_UNIFORMS_GAUSSIAN_SPLAT_UNIFORMS_H
