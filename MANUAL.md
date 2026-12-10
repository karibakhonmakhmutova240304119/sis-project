\# User Manual



\## Usage

After running `./scripts/start.sh`, use the following CLI commands:



\- \*\*Add student:\*\* `./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu`

\- \*\*List students:\*\* `./sis list`

\- \*\*Update student:\*\* `./sis update --id 1001 --email new@school.edu`

\- \*\*Delete student:\*\* `./sis delete --id 1001`



\## Orchestration Scripts

\- `./scripts/status.sh`: Check current container and network status.

\- `./scripts/stop.sh`: Stop containers gracefully.

\- `./scripts/reset.sh`: Wipe all data, volumes, and networks.

\- `./scripts/push.sh`: Push the application image to Docker Hub.

