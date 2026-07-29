/*
 * Copyright (C) 2017-2021, The LineageOS Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */


#include "init_msm8916_base.h"

using android::base::GetProperty;
using android::base::ReadFileToString;
using android::base::SetProperty;
using android::base::Trim;


int read_integer(const char* filename)
{
    FILE* file;
    int value = -1;

    file = fopen(filename, "r");

    if (!file)
        return -1;

    if (fscanf(file, "%d", &value) != 1)
        value = -1;

    fclose(file);

    return value;
}


static void set_property_pair(
        const char* prop1,
        const char* prop2,
        const char* value)
{
    SetProperty(prop1, value);
    SetProperty(prop2, value);
}


void set_cdma_properties(
        const char* operator_alpha,
        const char* operator_numeric,
        const char* network)
{
    SetProperty(
        "ro.cdma.home.operator.alpha",
        operator_alpha
    );

    SetProperty(
        "ro.cdma.home.operator.numeric",
        operator_numeric
    );

    SetProperty(
        "ro.telephony.default_network",
        network
    );

    SetProperty(
        "ril.subscription.types",
        "NV,RUIM"
    );

    SetProperty(
        "ro.telephony.default_cdma_sub",
        "0"
    );

    SetProperty(
        "ro.telephony.get_imsi_from_sim",
        "true"
    );

    SetProperty(
        "ro.telephony.ril.config",
        "newDriverCallU,newDialCode"
    );

    SetProperty(
        "telephony.lteOnCdmaDevice",
        "1"
    );
}


void set_dsds_properties()
{
    SetProperty(
        "ro.multisim.simslotcount",
        "2"
    );

    SetProperty(
        "ro.telephony.ril.config",
        "simactivation"
    );

    SetProperty(
        "persist.radio.multisim.config",
        "dsds"
    );

    SetProperty(
        "rild.libpath2",
        "/vendor/lib/libsec-ril-dsds.so"
    );
}


void set_gsm_properties()
{
    SetProperty(
        "telephony.lteOnCdmaDevice",
        "0"
    );

    SetProperty(
        "ro.telephony.default_network",
        "9"
    );
}


void set_lte_properties()
{
    SetProperty(
        "persist.radio.lte_vrte_ltd",
        "1"
    );

    SetProperty(
        "telephony.lteOnCdmaDevice",
        "0"
    );

    SetProperty(
        "telephony.lteOnGsmDevice",
        "1"
    );

    SetProperty(
        "ro.telephony.default_network",
        "10"
    );
}


void set_wifi_properties()
{
    SetProperty(
        "ro.carrier",
        "wifi-only"
    );

    SetProperty(
        "ro.radio.noril",
        "1"
    );
}


void set_fingerprint()
{
    std::string fingerprint =
        GetProperty(
            "ro.build.fingerprint",
            ""
        );

    if (!fingerprint.empty())
        return;


    std::string build_id =
        GetProperty(
            "ro.build.id",
            ""
        );

    std::string build_tags =
        GetProperty(
            "ro.build.tags",
            ""
        );

    std::string build_type =
        GetProperty(
            "ro.build.type",
            ""
        );

    std::string device =
        GetProperty(
            "ro.product.device",
            ""
        );

    std::string incremental =
        GetProperty(
            "ro.build.version.incremental",
            ""
        );

    std::string release =
        GetProperty(
            "ro.build.version.release",
            ""
        );


    std::string fingerprint_value =
        "samsung/" +
        device +
        "/" +
        device +
        ":" +
        release +
        "/" +
        build_id +
        "/" +
        incremental +
        ":" +
        build_type +
        "/" +
        build_tags;


    set_property_pair(
        "ro.build.fingerprint",
        "ro.boot.fingerprint",
        fingerprint_value.c_str()
    );
}


void set_common_properties()
{
    SetProperty(
        "ro.ril.telephony.mqanelements",
        "6"
    );


    SetProperty(
        "ro.boot.btmacaddr",
        "00:00:00:00:00:00"
    );


    if (access(SIMSLOT_FILE, F_OK) == 0) {

        int sim_count =
            read_integer(SIMSLOT_FILE);

        if (sim_count == 2)
            set_dsds_properties();
    }


    std::string serial_number;

    if (ReadFileToString(
            SERIAL_NUMBER_FILE,
            &serial_number)) {

        serial_number = Trim(serial_number);

        SetProperty(
            "ro.serialno",
            serial_number
        );
    }
}


void set_target_properties(
        const char* device,
        const char* model)
{
    SetProperty(
        "ro.product.device",
        device
    );

    SetProperty(
        "ro.product.vendor.device",
        device
    );

    SetProperty(
        "ro.product.model",
        model
    );

    SetProperty(
        "ro.product.vendor.model",
        model
    );


    set_fingerprint();

    set_common_properties();
}

