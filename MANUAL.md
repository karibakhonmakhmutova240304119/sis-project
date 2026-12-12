# User Manual

First start the system: `./scripts/start.sh`. After that use the `./sis` command from the project folder.

## Commands

### Add a student — all five fields are required

```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
```

### List students

```bash
./sis list
```

```
ID | Name | Surname | Dept | Email
----------------------------------------
1001 | Ali | Yilmaz | CSE | ali@school.edu
```

### Update a student — `--id` plus at least one field; other fields stay unchanged

```bash
./sis update --id 1001 --email ali.yilmaz@school.edu
```

### Delete a student

```bash
./sis delete --id 1001
```

## Rules for the data

| Field | Rule |
|---|---|
| `--id` | positive whole number, unique |
| `--name`, `--surname` | 1–100 characters |
| `--dept` | 1–50 characters |
| `--email` | valid format (`name@domain.tld`), unique |

## Error messages

| Message | Meaning |
|---|---|
| `--id must be a positive whole number` | The ID is not a number or is 0 / negative. |
| `Invalid email format` | The email is not valid. |
| `a student with this ID or email already exists` | ID or email is already used. |
| `Student not found` | No student with this ID (update / delete). |
| `All fields required` | `add` is missing one of the five options. |
| `cannot connect to the database` | PostgreSQL is not running — use `./scripts/status.sh`, then `./scripts/start.sh`. |

Operations and errors are logged with a timestamp. The log lines appear in the terminal (stderr) when you run `./sis`.

## Scripts

| Script | Purpose |
|---|---|
| `./scripts/start.sh` | Start everything (safe to run again). |
| `./scripts/status.sh` | Show containers, network and volume. |
| `./scripts/stop.sh` | Stop and remove containers and network. Data is kept. |
| `./scripts/reset.sh` | Remove everything including the data volume. |
| `./scripts/push.sh` | Push the image to Docker Hub (needs `docker login`). |
