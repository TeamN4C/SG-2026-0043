# SG-2026-0043 PoC

This package reproduces the destination security-context bypass in
[CVE-2026-92574](https://github.com/cri-o/cri-o/security/advisories/GHSA-pgj4-7h26-2r47)
against the upstream CRI-O v1.36.5 commit. It creates a checkpoint from a
privileged UID 0 process, restores it through a destination CRI request that
requires UID/GID 65534, no new privileges, no capabilities, and RuntimeDefault
seccomp, and compares the generated OCI spec with the process state reported by
`/proc/self/status` after restore.

All runtime state is created inside a disposable Docker container. The verifier
container is privileged and shares the host cgroup namespace because nested
CRI-O, runc, and CRIU require those facilities. It does not connect to a host
CRI socket or a Kubernetes cluster. Run it only on a dedicated disposable test
machine, never on production, shared infrastructure, or a shared CI runner.

## Requirements

- Docker Engine with privileged-container support
- Linux kernel with CRIU checkpoint/restore support
- Internet access during the image build and nested image pulls
- `linux/amd64` or `linux/arm64`

## Run

```bash
chmod +x run scenario.sh
./run
```

Success ends with:

```text
[PASS] restored UID 0 bypassed the destination runAsUser=65534 policy
```

The Docker container is removed when the run completes. The built verifier
image and Docker build cache remain in the host's local image store.

## Negative control

CRI-O v1.36.6 disables container restore by default. Building the same verifier
with the patched release must fail before a restored process is started and
must not print `[PASS]`.

```bash
docker build --pull \
  --build-arg CRIO_COMMIT=9209fd24af47bd91ffa36f0d47edb7729783be00 \
  -t sg-2026-0043-poc:patched .
docker run --rm --privileged --cgroupns=host sg-2026-0043-poc:patched
```
