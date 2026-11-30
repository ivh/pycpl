// This file is part of the PyHDRL Python language bindings
// Copyright (C) 2023-2026 European Southern Observatory
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.

#include "hdrlfunc/efficiency_bindings.hpp"

#include <memory>

#include <pybind11/pybind11.h>

#include "hdrlfunc/efficiency.hpp"


namespace py = pybind11;

void
bind_efficiency(py::module_& m)
{
  py::class_<hdrl::func::EfficiencyParameter,
             std::shared_ptr<hdrl::func::EfficiencyParameter>>
      efficiency_parameter_class(m, "EfficiencyParameter");

  efficiency_parameter_class.doc() = R"docstring(
      Parameters for the HDRL efficiency computation.

      These quantities enter the efficiency equation
      :math:`\epsilon(\lambda) = I_{std}(\lambda)\, 10^{[-0.4(A_p-A_m)E_x(\lambda)]}\, G\, E_{ph}(\lambda) / [T_{ex}\, A_{tel}\, I_{std-ref}(\lambda)]`:

      * `Am` : airmass of the observed standard-star spectrum
      * `Ap` : airmass at which the efficiency is computed (0 for above the
        atmosphere, or typically the tabulated airmass of the reference
        spectrum)
      * `G` : detector gain [e/ADU]
      * `Tex` : exposure time [s]
      * `Atel` : telescope collecting area [cm2]

      PyHDRL accepts these quantities as floats and fixes their uncertainties
      to zero. The HDRL C API's propagation of parameter uncertainties is not
      exposed.

      Create an instance with hdrl.func.Efficiency.create_parameter() or by
      calling the constructor directly.
      )docstring";
  efficiency_parameter_class.def(
      py::init<double, double, double, double, double>(), py::arg("Ap"),
      py::arg("Am"), py::arg("G"), py::arg("Tex"), py::arg("Atel"),
      R"docstring(
           Constructor for Efficiency parameter.

           Parameters
           ----------
           Ap : float
               Parameter to indicate if the efficiency is computed at
               airmass = 0, or at a given non zero value.
           Am : float
               Airmass at which the std star was observed.
           G : float
               Gain [e/ADU].
           Tex : float
               Exposure time [s].
           Atel : float
               Collecting area of the telescope [cm2].
           )docstring");

  py::class_<hdrl::func::EfficiencyResponseParameter,
             std::shared_ptr<hdrl::func::EfficiencyResponseParameter>>
      efficiency_response_parameter_class(m, "EfficiencyResponseParameter");

  efficiency_response_parameter_class.doc() = R"docstring(
      Parameters for the core response calculation used by
      hdrl.func.Efficiency.compute_response_core().

      These are the subset of efficiency parameters that enter the response
      equation: airmass terms (`Ap`, `Am`), detector gain `G` [ADU/e], and
      exposure time `Tex` [s]. Unlike hdrl.func.EfficiencyParameter they do
      not include the telescope collecting area.

      Create an instance with hdrl.func.Efficiency.create_response_parameter()
      or by calling the constructor directly.
      )docstring";
  efficiency_response_parameter_class.def(
      py::init<double, double, double, double>(), py::arg("Ap"), py::arg("Am"),
      py::arg("G"), py::arg("Tex"),
      R"docstring(
           Constructor for Efficiency Response parameter.

           Parameters
           ----------
           Ap : float
               Parameter to indicate if the efficiency is computed at
               airmass = 0, or at a given non zero value.
           Am : float
               Airmass at which the std star was observed.
           G : float
               Gain [ADU/e].
           Tex : float
               Exposure time [s].
           )docstring");

  py::class_<hdrl::func::Efficiency> efficiency_class(m, "Efficiency");

  efficiency_class.doc() = R"docstring(
      A hdrl.func.Efficiency class provides an interface to the HDRL
      efficiency computation. The efficiency of the instrument (including
      telescope and detector) is estimated as a 1D function of wavelength by
      comparing an observed flux-standard-star spectrum with a reference
      spectrum as it would be observed outside the Earth's atmosphere. It is
      used to monitor instrument performance and health. Wavelengths are in
      nm. Observations should be taken in photometric conditions. The
      observed and reference fluxes must be expressed in the same units
      (the reference is typically in erg/s/cm2/Angstrom).

      hdrl.func.Efficiency.compute() evaluates
      :math:`\epsilon(\lambda) = I_{std}(\lambda)\, 10^{[-0.4(A_p-A_m)E_x(\lambda)]}\, G\, E_{ph}(\lambda) / [T_{ex}\, A_{tel}\, I_{std-ref}(\lambda)]`,
      where :math:`E_{ph}` is the energy of one photon. The reference
      spectrum and the extinction curve are resampled with Akima
      interpolation onto the observed wavelength grid; the efficiency is
      defined only where those inputs overlap.

      The class cannot be instantiated. Use
      hdrl.func.Efficiency.create_parameter() to build the parameter object,
      then call hdrl.func.Efficiency.compute() to obtain the efficiency
      spectrum. The related hdrl.func.Efficiency.compute_response_core()
      method evaluates the raw response equation without telluric
      correction, velocity compensation, or the final spline interpolation.
      It wraps an experimental HDRL interface whose C API is not guaranteed to
      be stable.
      )docstring";
  efficiency_class
      .def_static(
          "create_parameter",
          [](double Ap, double Am, double G, double Tex, double Atel) {
            return std::make_shared<hdrl::func::EfficiencyParameter>(
                hdrl::func::Efficiency::create_parameter(Ap, Am, G, Tex, Atel));
          },
          py::arg("Ap"), py::arg("Am"), py::arg("G"), py::arg("Tex"),
          py::arg("Atel"), R"docstring(
          Create an HDRL efficiency parameter.

          Parameters
          ----------
          Ap : float
              Parameter to indicate if the efficiency is computed at
              airmass = 0, or at a given non zero value.
          Am : float
              Airmass at which the std star was observed.
          G : float
              Gain [e/ADU].
          Tex : float
              Exposure time [s].
          Atel : float
              Collecting area of the telescope [cm2].

          Returns
          -------
          hdrl.func.EfficiencyParameter
              A newly alocated parameter.
          )docstring")

      .def_static(
          "create_response_parameter",
          [](double Ap, double Am, double G, double Tex) {
            return std::make_shared<hdrl::func::EfficiencyResponseParameter>(
                hdrl::func::Efficiency::create_response_parameter(Ap, Am, G,
                                                                  Tex));
          },
          py::arg("Ap"), py::arg("Am"), py::arg("G"), py::arg("Tex"),
          R"docstring(
          Create an HDRL response parameter.

          Parameters
          ----------
          Ap : float
              Parameter to indicate if the efficiency is computed at
              airmass = 0, or at a given non zero value.
          Am : float
              Airmass at which the std star was observed.
          G : float
              Gain [ADU/e].
          Tex : float
              Exposure time [s].

          Returns
          -------
          hdrl.func.EfficiencyResponseParameter
              A newly alocated parameter.
          )docstring")

      .def_static(
          "compute",
          [](const std::shared_ptr<hdrl::core::Spectrum1D>& I_std_arg,
             const std::shared_ptr<hdrl::core::Spectrum1D>& I_std_ref,
             const std::shared_ptr<hdrl::core::Spectrum1D>& E_x,
             const std::shared_ptr<hdrl::func::EfficiencyParameter>& pars) {
            return hdrl::func::Efficiency::compute(*I_std_arg, *I_std_ref, *E_x,
                                                   *pars);
          },
          py::arg("I_std_arg"), py::arg("I_std_ref"), py::arg("E_x"),
          py::arg("pars"), R"docstring(
          Compute HDRL efficiency.

          Parameters
          ----------
          I_std_arg : hdrl.core.Spectrum1D
              Std star observed spectrum, wavelength in [nm].
          I_std_ref : hdrl.core.Spectrum1D
              Std start model spectrum, wavelength in [nm].
          E_x : hdrl.core.Spectrum1D
              Atm. extinction model spectrum, wavelength in [nm].
          pars : hdrl.func.EfficiencyParameter
              Parameters.

          Returns
          -------
          hdrl.core.Spectrum1D
              Efficiency.
          )docstring")

      .def_static(
          "compute_response_core",
          [](const std::shared_ptr<hdrl::core::Spectrum1D>& I_std_arg,
             const std::shared_ptr<hdrl::core::Spectrum1D>& I_std_ref,
             const std::shared_ptr<hdrl::core::Spectrum1D>& E_x,
             const std::shared_ptr<hdrl::func::EfficiencyResponseParameter>&
                 pars) {
            return hdrl::func::Efficiency::compute_response_core(
                *I_std_arg, *I_std_ref, *E_x, *pars);
          },
          py::arg("I_std_arg"), py::arg("I_std_ref"), py::arg("E_x"),
          py::arg("pars"), R"docstring(
          Compute HDRL response core.

          Parameters
          ----------
          I_std_arg : hdrl.core.Spectrum1D
              Std star observed spectrum, wavelength in [nm].
          I_std_ref : hdrl.core.Spectrum1D
              Std start model spectrum, wavelength in [nm].
          E_x : hdrl.core.Spectrum1D
              Atm. extinction model spectrum, wavelength in [nm].
          pars : hdrl.func.EfficiencyParameter
              Parameters.

          Returns
          -------
          hdrl.core.Spectrum1D
              Response.
          )docstring");
}
