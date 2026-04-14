# Publishing Home's Sensor Data over MQTT

This project is meant to collect sensor data around house and publish to MQTT broker.

Currently this project supports:

* SCD41 for accurate CO2 measurement
* xxx


## Let's Get Started

The development is based on VSCode and the extension [Arduino Community Edition](https://marketplace.visualstudio.com/items?itemName=vscode-arduino.vscode-arduino-community).

### Configuration

Please specify the MQTT broker information in `config.h` as an examples in `config.h.example`.

Anyways, to generate `version.h` every commit, please link `pre-commit` inside `.git/hooks/` to `tools/git_update_version.sh` by

```bash
cd .git/hooks/
ln -sf ../../tools/git_update_version.sh pre-commit
```

### Hardware Connections

x

### Firmware Operation

x

### Running MQTT Broker for Testing

```bash
cd tools/mosquitto
docker compose up
```


## Resources

### Hardware References

* [All versions' schematics](https://github.com/Xinyuan-LilyGO/LilyGO-T-Beam)
* [V0.7 information](https://tinymicros.com/wiki/TTGO_T-Beam)

* [LiLy TTGO T-Beam 0.7](http://www.lilygo.cn/prod_view.aspx?TypeId=50033&Id=1237&FId=t3:50033:3)
* [LiLy TTGO T-Beam 1.1](http://www.lilygo.cn/claprod_view.aspx?TypeId=62&Id=1281&FId=t28:62:28)

* [SoftRF](https://github.com/lyusupov/SoftRF/wiki/Prime-Edition-MkII)

* TTGO-T-Beam Rev.0.7 Pinout

![0.7](images/T-Beam%20V0_7.png)

* TTGO-T-Beam Rev.1.0 Pinout

![1.0](images/T-Beam%20V1_0.png)

* TTGO-T-Beam Rev.1.1 Pinout

![1.1](images/T-Beam%20V1_1.png)

### Examples

* [Examples for each peripheral on T-Beam](https://github.com/Xinyuan-LilyGO/LilyGo-LoRa-Series)
