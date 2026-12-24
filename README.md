# ABT_HA_App_Template

Start an independent ESP32 DevKit V4 application with a pinned ABT SDK.
After the startup prompt, BOOT toggles a logical Home Assistant switch.
Serial at 115200 shows transitions even without MQTT. No relay or extra
wiring is needed. Check HA shows the current state after reconnect.

## Create an app

This starter pins ABT SDK `v0.2.2`, a development baseline, not production
firmware. Review the [hardware limitations](platform/abt/CHANGELOG.md) and
[upgrade procedure](platform/abt/docs/releases.md). Version the app independently.

Use **Use this template** on GitHub, then clone **your new repository**
with `git clone --recurse-submodules <your-repository-url>`. You need SSH
access to the SDK and its six dependencies. Open the app root, not the SDK.

If `platform/abt/sdk/devcontainer/Dockerfile` is missing, first run
`git submodule update --init --recursive`. If a generator copied the files
but omitted the gitlink (`git ls-files --stage platform/abt` prints nothing),
restore the initial template pin from the new repository root:

```sh
git submodule add git@github.com:Tarnauca/ABT_HA_mDX.git platform/abt
git -C platform/abt checkout --detach afc77e137c477138f764dc3ba5ef25ac1a0042eb
git submodule update --init --recursive
git add .gitmodules platform/abt
git commit -m "build: restore template SDK pin"
```

With Docker, VS Code and Dev Containers installed, run **Dev Containers:
Reopen in Container**. The [container](.devcontainer/devcontainer.json)
builds from the pinned SDK recipe. The first build needs network access.
On native Linux the container mounts the host `/dev` tree and allows USB
serial, CDC ACM and traditional TTY devices without privileged mode. Use
only on a trusted workstation. Rebuild once after updating the configuration.
Connect a board and use `pio device list` to select the current port.
On WSL attach the device to the distro first.

## Deployment settings

[deployment.ini](deployment.ini) contains public development defaults.
Change both passwords before deployment: copy only the `[provisioning]` and
`[ota]` password entries with their sections to `deployment.local.ini` here
and replace both values. Use distinct 8-63 character printable ASCII values
without quotes. Never commit private values or share built images.
No passwords are generated. Rebuild after edits. For deployment use
`ABT_RELEASE=1 ABT_DEPLOYMENT=1 pio run -e app` from a clean checkout.
See [deployment settings](platform/abt/docs/dev-environment.md#deployment-settings).

## Develop

Change `custom_abt_app_name` and the board profile in [platformio.ini](platformio.ini).
Set the independent app [VERSION](VERSION). Define hardware in [pins.h](src/pins.h)
and [app_components.cpp](src/app_components.cpp); bind events in
[application.cpp](src/application.cpp). Keep the platform runtime unchanged.

Run **ABT: Verify firmware** from VS Code Tasks or use the terminal:

```sh
pio run
python3 test/check_firmware.py
```

For a clean release check use `ABT_RELEASE=1 pio run`. No task flashes a
device unless you explicitly choose upload. **ABT: Upload OTA** builds `app`
and asks for the device IP or hostname. The new task still needs live hardware
verification. See the [OTA guide](platform/abt/docs/dev-environment.md#ota-upload)
for network requirements and credential rotation.

To upgrade, fetch in `platform/abt`, check out the desired published commit
there, run `git submodule update --init --recursive` **inside the SDK**,
rebuild the container and test before recording `platform/abt` in the app.
Template changes do not propagate into generated repos.

## CI

Configure the repository Actions secret `ABT_CI_READ_TOKEN` with read-only
contents access to this repository, the SDK and nested libraries. Secrets
are not copied into generated apps. Run **Build application** manually after
setup or push to `main`. CI verifies the compiled image and clean revisions.