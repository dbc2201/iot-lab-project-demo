# Lab 05: CI/CD Pipeline and Code Review

**Duration**: 2 hours
**Difficulty**: Intermediate
**Prerequisites**: Labs 01-04 completed, GitHub account

---

## Learning Objectives

By the end of this lab, you will be able to:

1. Understand continuous integration and continuous deployment (CI/CD)
2. Configure GitHub Actions for automated testing
3. Create and review pull requests
4. Collaborate using Git branching workflows
5. Interpret CI/CD pipeline results

---

## Materials Required

| Item | Requirement |
|------|-------------|
| Computer | With Git and VS Code |
| GitHub Account | Free account |
| Internet Connection | For GitHub access |

**Note**: No Arduino hardware needed for this lab!

---

## Part 1: Understanding CI/CD (20 minutes)

### 1.1 What is CI/CD?

**Continuous Integration (CI)**:
- Automatically build and test code on every push
- Catch bugs early before they reach production
- Ensure code from different developers works together

**Continuous Deployment (CD)**:
- Automatically deploy code after tests pass
- Reduce manual deployment errors
- Enable faster release cycles

### 1.2 The CI/CD Pipeline

```
Developer Pushes Code
         │
         ▼
    ┌─────────┐
    │  Build  │ ← Compile the code
    └────┬────┘
         │
         ▼
    ┌─────────┐
    │  Test   │ ← Run unit tests
    └────┬────┘
         │
         ▼
    ┌─────────┐
    │ Deploy  │ ← (Optional) Deploy to production
    └─────────┘
```

### 1.3 Benefits for Embedded Development

- Catch compilation errors before flashing hardware
- Run tests without physical hardware
- Ensure consistent build environment
- Document build process

---

## Part 2: GitHub Actions Configuration (25 minutes)

### 2.1 Examine the Workflow File

Open `.github/workflows/ci.yml`:

```yaml
name: CI

on:
  push:
    branches: [main, develop]
  pull_request:
    branches: [main, develop]

jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
      - name: Install PlatformIO
        run: pip install platformio
      - name: Build project
        run: pio run -e uno_r4_wifi
```

### 2.2 Key Workflow Components

| Component | Purpose |
|-----------|---------|
| `on:` | Trigger events (push, pull_request) |
| `jobs:` | Groups of steps to run |
| `runs-on:` | Execution environment |
| `steps:` | Individual commands |
| `uses:` | Reusable action |
| `run:` | Shell command |

### 2.3 Our Pipeline Jobs

1. **build**: Compile for Arduino Uno R4 WiFi
2. **test**: Run unit tests on native platform
3. **build-labs**: Build all 6 lab versions

**Exercise 2.1**: How many test jobs run in parallel?

---

## Part 3: Create a GitHub Repository (20 minutes)

### 3.1 Fork or Create Repository

Option A - Fork the template:
1. Go to the template repository
2. Click "Fork"
3. Name it `IOT101-SmartClassroom-YourName`

Option B - Create new repository:
1. Go to github.com/new
2. Name: `IOT101-SmartClassroom`
3. Initialize with README: No

### 3.2 Push Your Local Code

```bash
# Add remote
git remote add origin https://github.com/YOUR_USERNAME/IOT101-SmartClassroom.git

# Push to GitHub
git push -u origin main
```

### 3.3 View Actions Tab

1. Go to your repository on GitHub
2. Click "Actions" tab
3. Watch the workflow run

**Expected Result**: Build and test jobs should pass (green checkmarks).

---

## Part 4: Create a Feature Branch (20 minutes)

### 4.1 The Git Flow

```
main (stable)
  │
  ├── develop (integration)
  │     │
  │     ├── feature/new-sensor
  │     │
  │     └── feature/ui-improvements
  │
  └── hotfix/critical-bug
```

### 4.2 Create a Feature Branch

```bash
# Ensure you're on main
git checkout main
git pull

# Create feature branch
git checkout -b feature/add-sensor-status

# Verify branch
git branch
```

### 4.3 Make a Small Change

Edit `src/main.cpp` to add a status indicator. Find the display section and add:

```cpp
// Add after humidity display
Serial.print(F("Sensor Status: "));
Serial.println(dataValid ? "OK" : "ERROR");
```

### 4.4 Commit and Push

```bash
git add src/main.cpp
git commit -m "Add sensor status indicator to display output"
git push -u origin feature/add-sensor-status
```

---

## Part 5: Create a Pull Request (25 minutes)

### 5.1 Open Pull Request

1. Go to your repository on GitHub
2. Click "Compare & pull request" button
3. Fill in the template:

**Title**: `Add sensor status indicator`

**Description**:
```markdown
## Summary
Add a sensor status indicator to the serial output.

## Changes Made
- Added "Sensor Status: OK/ERROR" line to display output

## Testing Performed
- [x] Unit tests pass locally
- [x] Build succeeds for Arduino
```

4. Click "Create pull request"

### 5.2 Observe CI Running

GitHub Actions will automatically:
1. Build the code
2. Run unit tests
3. Build all lab versions

Watch the checks appear at the bottom of the PR.

### 5.3 Review CI Results

Click on "Details" next to each check:
- **build**: Compilation log
- **test**: Unit test results
- **build-labs**: Each lab version

### 5.4 Address Any Failures

If a check fails:
1. Click "Details" to see the error
2. Fix the issue locally
3. Push the fix:
   ```bash
   git add .
   git commit -m "Fix: <description>"
   git push
   ```
4. CI will re-run automatically

---

## Part 6: Code Review Process (20 minutes)

### 6.1 Self-Review Your PR

Before requesting review:
- [ ] Code compiles without warnings
- [ ] All tests pass
- [ ] Changes match the PR description
- [ ] No debug code or commented-out code

### 6.2 Request a Review

1. Click the gear icon next to "Reviewers"
2. Select a classmate or instructor
3. Wait for their review

### 6.3 Respond to Feedback

If reviewer requests changes:
1. Make changes locally
2. Push updates
3. Reply to comments explaining changes
4. Mark conversations as resolved

### 6.4 Merge the PR

Once approved:
1. Click "Merge pull request"
2. Click "Confirm merge"
3. Delete the feature branch (optional)

### 6.5 Update Local Repository

```bash
git checkout main
git pull
git branch -d feature/add-sensor-status
```

---

## Part 7: Intentional Failure Exercise (10 minutes)

### 7.1 Create a Failing Test

Let's practice fixing CI failures:

```bash
git checkout -b feature/failing-test
```

Edit `test/native/test_sensor_validator/test_main.cpp`, add:

```cpp
void test_intentionally_failing() {
    TEST_ASSERT_TRUE(false);  // This will fail!
}
```

Add to main():
```cpp
RUN_TEST(test_intentionally_failing);
```

### 7.2 Push and Observe Failure

```bash
git add .
git commit -m "Add intentionally failing test"
git push -u origin feature/failing-test
```

Open a PR and watch CI fail.

### 7.3 Fix the Failure

Remove the failing test:
```bash
git revert HEAD
git push
```

Watch CI pass again.

---

## Discussion Questions

1. Why run tests on every push rather than just before release?

2. What are the advantages of code review before merging?

3. How does CI/CD reduce "works on my machine" problems?

4. Why do we build all 6 lab versions in CI?

5. What would you add to the CI pipeline for a production system?

---

## Troubleshooting

### Actions tab not visible

1. Ensure you pushed the `.github/workflows/` directory
2. Check repository settings for Actions permissions

### CI fails with "permission denied"

1. Check workflow has correct permissions
2. Ensure secrets are not needed for public repos

### Branch not showing on GitHub

```bash
git push -u origin your-branch-name
```

### Merge conflicts

1. Update main: `git checkout main && git pull`
2. Merge main into feature: `git merge main`
3. Resolve conflicts in VS Code
4. Commit and push

---

## Submission Checklist

- [ ] GitHub repository created
- [ ] CI pipeline runs successfully
- [ ] Feature branch created
- [ ] Pull request opened with proper description
- [ ] CI passed on PR
- [ ] PR reviewed and merged
- [ ] Intentional failure exercise completed
- [ ] Discussion questions answered
- [ ] Lab report completed

---

## Next Lab Preview

In Lab 06, you will:
- Configure WiFi credentials
- Connect to ThingSpeak cloud platform
- Build a real-time IoT dashboard

**Prepare**:
- Create a free ThingSpeak account at thingspeak.com
- Note your WiFi network name and password
