# Build manifest

- CRI-O: v1.36.5, commit `dcd680fd83e792a9b625d38cc03c609722bd0baf`
- Go build image: `golang:1.26.3-bookworm@sha256:386d475a660466863d9f8c766fec64d7fdad3edac2c6a05020c09534d71edb4b`
- crictl: v1.35.0
  - linux/amd64 SHA-256: `2e141e5b22cb189c40365a11807d69b76b9b3caced89fac2f4ec879408ce2177`
  - linux/arm64 SHA-256: `519071de89b64c43e2a1661bb5489c6c3fd5e9e5fcef75e50e542b0c891f1118`
- pause image: `registry.k8s.io/pause@sha256:278fb9dbcca9518083ad1e11276933a2e96f23de604a3a08cc3c80002767d24c`
- BusyBox image: `docker.io/library/busybox@sha256:73aaf090f3d85aa34ee199857f03fa3a95c8ede2ffd4cc2cdb5b94e566b11662`

The Dockerfile verifies the crictl archive before extraction. CRI-O is checked
out by full commit ID, and Go verifies downloaded modules against the upstream
`go.sum`. Debian package versions are resolved from the Bookworm repositories
at build time and are not claimed to be bit-for-bit reproducible.
