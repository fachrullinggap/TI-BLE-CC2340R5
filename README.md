# Basic BLE Project

## Table of Contents

* [Introduction](#Introduction)
* [Hardware Prerequisites](#Hardware_Prerequisites)
* [Software Prerequisites](#Software_Prerequisites)
* [Device Roles](#Device_Roles)
* [GATT Profiles](#GATT_Profiles)
    * [Device Info](#Device_Info)
        * [Service Table](#DI_Service_Table)
    * [Simple GATT](#Simple_GATT)
        * [Service Table](#SG_Service_Table)
* [L2CAP COC Service](#L2CAP_COC_Service)
* [Usage](#Usage)
    * [UART](#UART)
    * [Central](#Central)
        * [Booting](#Booting)
        * [Connecting](#Connecting)
    * [Peripheral](#Peripheral)
        * [Booting](#Booting)
        * [Connecting](#Connecting)
        * [Characteristic 1 (UUID: FFF1)](#char1)
        * [Characteristic 2 (UUID: FFF2)](#char2)
        * [Characteristic 3 (UUID: FFF3)](#char3)
        * [Characteristic 4 (UUID: FFF4)](#char4)
        * [Characteristic 5 (UUID: FFF5)](#char5)
    * [Multi Role](#Multi_Role)
    * [L2CAP COC Service](#L2CAP_COC_Service)
* [Support](#Support)

## <a name="Introduction"></a>Introduction

The `Basic BLE` project implements a simple Bluetooth low-energy device with multiple simultaneous connection roles, GATT services and demonstrates the TI Simple Profile.
<br>This project can be a framework for developing many different applications with any BLE role.

## <a name="Hardware Prerequisites"></a>Hardware Prerequisites

The default `Basic BLE` board configuration uses the device's LaunchPad development kit.

## <a name="Software_Prerequisites"></a>Software Prerequisites

For information on what versions of Code Composer Studio and IAR Embedded Workbench to use, see the Release Notes. In addition, please refer to the [User's Guide](https://dev.ti.com/tirex/explore/node?node=AFX6v43sobHV7V3aGkO78g) for information on importing this project into your IDE workspace and build/run.

## <a name="Device_Roles"></a>Device Roles

The Basic BLE project demonstrate a variety of BLE roles:

| BLE Role | Description |
|---|---|
| Broadcaster | The device is an advertiser that is non-connectable |
| Observer | The device scans for advertisements but cannot initiate connections |
| Peripheral | The device is an advertiser that is connectable and operates as peripheral in a single or multiple link-layer connection |
| Central | The device scans for advertisements and initiates connections and operates as a central in a single or multiple link-layer connections |
| Central + Broadcaster | The device scans for advertisements and initiates connections and operates as a central in a single or multiple link-layer connections. In addition, the device is an advertiser that is non-connectable |
| Peripheral + Observer | The device is an advertiser that is connectable and operates as peripheral in a single or multiple link-layer connection. In addition, the device scans for advertisements but cannot initiate connections |
| Peripheral + Central | The device is an advertiser that is connectable and operates as peripheral in a single or multiple link-layer connection. In addition, the device scans for advertisements and initiates connections and operates as a central in a single or multiple link-layer connections |

The default device role for the Basic BLE project is a Peripheral. The device role can be configured using the "Device Role" option in SysConfig located within the BLE stack module.

[Image: Device Role SysConfig selection]

## <a name="GATT_Profiles"></a>GATT Profiles

### <a name="DI_Service"></a>Device Info

The Device Info Service is based on version 1.1 of the Bluetooth Device Information Service specifications. It exposes manufacturer and/or vendor information about a device.

#### <a name="DI_Service_Table"></a>Service Table

| Description | UUID | Format | Properties |
|---|---|---|---|
| Device Information Service | 180A | *Service declaration* | Read |
| System ID | 2A23 | 8 bytes uint8 | Read |
| Model Number | 2A24 | 21 bytes uint8 | Read |
| Serial Number | 2A25 | 21 bytes uint8 | Read |
| Firmware Revision | 2A26 | 21 bytes uint8 | Read |
| Hardware Revision | 2A27 | 21 bytes uint8 | Read |
| Software Revision | 2A28 | 21 bytes uint8 | Read |
| Manufacturer Name | 2A29 | 21 bytes uint8 | Read |
| IEEE Regulatory Certification | 2A2A | The length of this characteristic is not fixed | Read |
| PnP ID | 2A50 | 7 bytes uint8 | Read |

### <a name="Simple_GATT"></a>Simple GATT

The Simple GATT profile is an example of a non-Bluetooth registered profile. It demonstrates various types of characteristics, permissions, and properties.

#### <a name="SG_Service_Table"></a>Service Table

| Description | UUID | Format | Properties |
|---|---|---|---|
| Simple GATT Service | F000**FFF0**-0451-4000-B000-000000000000 | *Service declaration* | Read |
| Characteristic 1 | F000**FFF1**-0451-4000-B000-000000000000 | 1 byte uint8 | Read / Write |
| Characteristic 2 | F000**FFF2**-0451-4000-B000-000000000000 | 1 byte uint8 | Read |
| Characteristic 3 | F000**FFF3**-0451-4000-B000-000000000000 | 1 byte uint8 | Write |
| Characteristic 4 | F000**FFF4**-0451-4000-B000-000000000000 | 1 byte uint8 | Read / Write / Notify |
| Characteristic 5 | F000**FFF5**-0451-4000-B000-000000000000 | 5 bytes uint8 | Read (Authentication required) |

### <a name="L2CAP_COC_Service"></a>L2CAP CoC Service

The L2CAP Connection Oriented Channels (L2CAP COC) feature implements "LE Credit Based Flow Control Mode" of operation of the L2CAP layer, over Connection Oriented Channel (COC).
<br> This example echoes the data received over l2cap layer from a peer device while changing the payload upper-case to lower-case and vice versa.

## <a name="Usage"></a>Usage

To interact with the application over Bluetooth, you may use any device that can act as a BLE Central device, such as

* iOS with the apps SimpleLink Connect or other Bluetooth LE application
* Android with the apps SimpleLink Connect or other Bluetooth LE application
* A CC26xx/CC13xx/CC23xx LaunchPad running the sample app host_test from a compatible SDK with the PC tool BTool from the same SDK.

### <a name="UART"></a>UART

This application uses the UART peripheral to provide an interface for the application. The UART is only used for display messages.

We recommend using a terminal program that can parse ANSI/VT100 color codes, such as Tera Term, PuTTY, Code Composer Studio Terminal, etc., to monitor the LaunchPad UART output.

The following default parameters are used for the UART peripheral for display:

| UART Param | Default Values |
|---|---|
| Baud Rate | 115200 |
| Data length | 8 bits |
| Parity | None |
| Stop bits | 1 bit |
| Flow Control | None |

### <a name="Central"></a>Central

When the device role is set to "Central", the project implements a Bluetooth low-energy central device. The application can be configured to filter and connect to peripheral devices with the TI Simple Profile UUID, such as devices with the basic_ble project having a peripheral device role configuration. To enable this behavior, set Discover devices by service UUID to TRUE in SysConfig (under Observer Configuration).

#### <a name="Booting"></a>Booting

Once the application starts, the output to the terminal will report its address and ready to begin discovery, as shown below:

[Image: Central Booting Terminal Output]

When using the menu, you can navigate to the next option by pressing the left button (BTN-1), while the right button (BTN-2) allows you to select an item. If you need to go back to the previous screen, long press the left button (BTN-1), and to return to the main menu, long press the right button (BTN-2).

#### <a name="Connecting"></a>Connecting

The first option on the menu `Scanning` can be selected to move to the `Scanning Menu`:

[Image: Scanning Menu]

On the `Scanning Menu` , `Scan` can be selected to begin discovering devices that are broadcasting BLE advertisements. This will report the number of discovered devices:

[Image: Scanning Results]

Go back to the `Main Menu` and select `Connection` to move to the `Connection Menu`:

[Image: Connection Menu]

Select `Connect` view the list of devices, and use the left button (BTN-1) to go through the available devices. When you find the device you are trying to connect to, press the right button (BTN-2) to connect to. This will display information such as the number of connections, the address of the connected peripheral device, and the pairing status (if enabled):

[Image: Central Connection Info]

Once connected select `Work with` and select the connected device:

[Image: Central Work With Menu]

### <a name="Peripheral"></a>Peripheral

When the device role is set to "Peripheral", the project implements a Bluetooth low-energy peripheral device with GATT services and demonstrates the TI Simple Profile.

#### <a name="Booting"></a>Booting

Once the application starts, the output to the terminal will report its address and the fact that it is advertising:

[Image: Peripheral Booting Terminal Output]

#### <a name="Connecting"></a>Connecting

Using mobile application to scan for the device, you should see a device with the name of 'Basic BLE project' (note that the navigation might be slightly different depending on your mobile application):

[Image: Mobile App Scan]

If there is more than one device called SimplePeripheral, the RSSI on the right can be used to find which device you are trying to connect to. Press the chevron button to connect to the device. Once connected, the terminal window will show the address of the connected device (smartphone):

[Image: Peripheral Connected Terminal Output]

After a connection is formed, you will also have the option to switch which physical layer (PHY) preference is used. Use the right button (BTN-2) to move to the `Connection Menu`, another press to select on the right button (BTN-2) `Work with` and select the connected device.

[Image: Peripheral Work With Menu]

In the SimpleLink Connect you should be able to see various information about the device:

[Image: Mobile App Device Info]

Scrolling down should show all 5 characteristics. The following sections detail the functions and operations of each of the characteristics.

##### <a name="char1"></a>Characteristic 1 (UUID: FFF1)

This characteristic demonstrates both read and write properties, and it contains a 1-byte-long value. As shown below, there are 2 circles, one with an "Read" and one with a "Write":

[Image: Mobile App Characteristic 1]

The read button can be used to read a value. If the Simple Peripheral device has changed the value of the characteristic (i.e. by using a button press), then pressing the read button will show the updated value in the mobile application:

[Image: Mobile App Characteristic 1 Read Value]

Note that the terminal window will print the value in decimal. The value will also be updated in the mobile application:

[Image: Mobile App Characteristic 1 Write Value]

##### <a name="char2"></a>Characteristic 2 (UUID: FFF2)

This characteristic has read property only. Its value can be read following the same procedure as is detailed for characteristic 1. It has a default value of 0x02.

##### <a name="char3"></a>Characteristic 3 (UUID: FFF3)

This characteristic has write property only. Its value can be written to following the same procedure as is detailed for characteristic 1. It has a default value of 0x03.

##### <a name="char4"></a>Characteristic 4 (UUID: FFF4)

This characteristic has notify property only. It is a single byte, and it is set to whatever value is contained in characteristic 3 (this value can be changed by writing to characteristic 3). Under `Characteristic 4` there is a circle with notification section and enable button. Pressing this button will enable notifications, and this characteristic will be updated and will display the value contained in characteristic 3:

[Image: Mobile App Characteristic 4 Notification]

##### <a name="char5"></a>Characteristic 5 (UUID: FFF5)

This characteristic has read property only. It is 5 bytes, and its default value is 0x0102030405. It differs from the other characteristics in that it requires authentication. This is done by pairing the smartphone with the Simple Peripheral device. The process of doing this varies depending on the smartphone application and the operating system that is being used. Please see documentation on the operating system that you are using for more details. Some documentation for iOS can be found **[here](https://support.apple.com/en-us/HT204091)**, and some for Android can be found **[here](https://support.google.com/nexus/answer/2819579?hl=en)**. If the Simple Peripheral device and the smartphone have not been paired, you will not see anything when you press the read button (this includes reading the characteristic user description).

When prompted for a passcode on the phone to pair, insert the passcode: 123456. Once the devices are paired, pressing the read button will show the characteristic's value as shown below:

[Image: Mobile App Characteristic 5 Read Value]

### <a name="Multi_Role"></a>Multi Role

When the device role is set to "Peripheral+Central", the project implements a Bluetooth low-energy "multi role" device and demonstrates the capabilities of the Texas Instruments BLE stack to function in multiple simultaneous connection roles.

Specifically, the project is capable of functioning as a central and a peripheral simultaneously, in any combination, while maintaining up to the amount of connections defined by `MAX_NUM_BLE_CONNS`:

[Image: Multi Role SysConfig Selection]

### <a name="L2CAP_COC_Service"></a>L2CAP CoC Service

The `l2cap_coc_example` starts with the green LED. Once a Bluetooth LE connection has been created, the device might initiate the l2cap channel establishment sequence. Whether this device will initiate the l2cap channel establishment sequence is determined by "L2CAP COC initiate connection". Once an l2cap channel established, each time the peer writes data to the device (using the "L2CAP_SendData" API), the device will echo the received data (it also changes upper case to lower case and vice versa) and will send it back to the peer using L2CAP interface. The example will toggle the LEDs (changed from green to red and vice versa) each time the device sends an echo message.

To interact with the application over Bluetooth, you may use any device that can act as a host device, such as HCI_TEST, HOST_TEST or another basic-ble with L2CAP CoC enabled.

## <a name="Support"></a>Support

Visit [TI Developer Zone](https://dev.ti.com/) to find the User's Guide and more training resources (SimpleLink Academy labs). Leverage the [E2E forums](https://e2e.ti.com) for technical support.

---
TI is a global semiconductor design and manufacturing company. Innovate with 100,000+ analog ICs and embedded processors, along with software, tools and the industry's largest sales/support staff.

[&copy; Copyright 1995-2025](http://www.ti.com/corp/docs/legal/copyright.shtml), Texas Instruments Incorporated. All rights reserved. <br>
[Trademarks](http://www.ti.com/corp/docs/legal/trademark/trademrk.htm) | [Privacy policy](http://www.ti.com/corp/docs/legal/privacy.shtml) | [Terms of use](http://www.ti.com/corp/docs/legal/termsofuse.shtml) | [Terms of sale](http://www.ti.com/lsds/ti/legal/termsofsale.page)