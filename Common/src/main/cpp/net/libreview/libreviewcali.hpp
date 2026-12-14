/*      This file is part of Juggluco, an Android app to receive and display         */
/*      glucose values from Freestyle Libre 2, Libre 3, Dexcom G7/ONE+ and           */
/*      Sibionics GS1Sb sensors.                                                     */
/*                                                                                   */
/*      Copyright (C) 2021 Jaap Korthals Altes <jaapkorthalsaltes@gmail.com>         */
/*                                                                                   */
/*      Juggluco is free software: you can redistribute it and/or modify             */
/*      it under the terms of the GNU General Public License as published            */
/*      by the Free Software Foundation, either version 3 of the License, or         */
/*      (at your option) any later version.                                          */
/*                                                                                   */
/*      Juggluco is distributed in the hope that it will be useful, but              */
/*      WITHOUT ANY WARRANTY; without even the implied warranty of                   */
/*      MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                         */
/*      See the GNU General Public License for more details.                         */
/*                                                                                   */
/*      You should have received a copy of the GNU General Public License            */
/*      along with Juggluco. If not, see <https://www.gnu.org/licenses/>.            */
#pragma once
#include <cmath>
#include <type_traits>
#include "SensorGlucoseData.hpp"
#include "calibrate/Calibrate.hpp"
#include "settings/settings.hpp"

/* The mg/dL value to upload to Libreview for one sensor sample: the calibrated value when
   Settings->Exchange data->Libreview->"Send calibrated values" is on and a calibration
   applies to the sample's time, the raw sensor value otherwise. Samples that predate the
   first calibration keep the raw value, so an old calibration never rewrites them.

   NaN means "send no record for this sample": the calibration places the true value where
   this series could not have stored it, so the record is dropped exactly as it would be if
   the sensor had been accurate, instead of fabricating one from the raw value. */
template <typename DT>
inline float libreviewMgdL(const SensorGlucoseData *sens,const DT &el) {
    if(sens&&settings->data()->libreviewCalibrated) {
        CalibrateForward<DT> cali(sens,settings->data()->CalibratePast);
        if(cali.size()>0) {
            const double calibrated=cali.forwardvalue(el);
            if(!std::isnan(calibrated)) {
                /* What this series could have reported: history 38..501 mg/dL (glu[1] in
                   381..5019), stream 1..551 (g && g<552), half a milligram inside the edge
                   so the integer paths cannot round out. */
                const bool fits=std::is_same_v<DT,Glucose>
                    ?(calibrated>=37.5&&calibrated<501.5)
                    :(calibrated>=0.5&&calibrated<551.5);
                return fits?static_cast<float>(calibrated):NAN;
                }
            }
        }
    return static_cast<float>(el.getmgdL());
    }
