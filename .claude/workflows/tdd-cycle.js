export const meta = {
  name: 'tdd-cycle',
  description: 'Run one Red-Green-Refactor TDD cycle for a step of the Bowling Game Kata, then prepare a review package for the human. Also supports a commit-only mode once a human approves a step.',
  whenToUse: 'When the user wants to drive one increment of TDD (red -> green -> verify/refactor loop -> review prep) for this repo. Call once per step; the caller decides after reviewing whether to run it again for the next step or a rework of the same step. Call with args.action === "commit" after a human approves a step\'s review, to commit it.',
  phases: [
    { title: 'Red' },
    { title: 'Green' },
    { title: 'Verify & Refactor' },
    { title: 'Review Prep' },
    { title: 'Commit' },
  ],
}

// The workflow runtime has been observed to deliver `args` as a JSON-encoded
// string (rather than the parsed object) when invoking a named workflow —
// normalize defensively instead of trusting the declared type.
let cfg = args
if (typeof cfg === 'string') {
  try {
    cfg = JSON.parse(cfg)
  } catch (e) {
    throw new Error(`tdd-cycle got a string args that isn't valid JSON: ${cfg}`)
  }
}

if (!cfg || typeof cfg !== 'object') {
  throw new Error(`tdd-cycle requires an args object, got: ${JSON.stringify(args)}`)
}

if (cfg.action === 'commit') {
  if (typeof cfg.step === 'undefined' || !cfg.stepName) {
    throw new Error(`tdd-cycle commit action requires {step, stepName} — got: ${JSON.stringify(cfg)}`)
  }
  const commitStepDir = `docs/temp/step-${String(cfg.step).padStart(2, '0')}-${cfg.stepName}`
  phase('Commit')
  const commit = await agent(
    `A human has approved step ${cfg.step} ("${cfg.stepName}") after reviewing ${commitStepDir}/REVIEW.md.
${cfg.approvalNote ? `Reviewer note: ${cfg.approvalNote}` : ''}

Stage and commit exactly the files belonging to this step (production code, test files, and the ${commitStepDir}/PLAN.md and REVIEW.md docs). Do not commit unrelated or stray changes — check git status first. Create one new commit, do not amend, do not push.`,
    { label: 'commit', phase: 'Commit', agentType: 'tdd-commit' }
  )
  log(`COMMIT done for step ${cfg.step} ("${cfg.stepName}")`)
  return { step: cfg.step, stepName: cfg.stepName, commit }
}

if (typeof cfg.step === 'undefined' || !cfg.stepName || !cfg.feature) {
  throw new Error(`tdd-cycle requires {step, stepName, feature} for the default cycle action — got: ${JSON.stringify(cfg)}`)
}

const RED_SCHEMA = {
  type: 'object',
  properties: {
    planPath: { type: 'string' },
    testFiles: { type: 'array', items: { type: 'string' } },
    redReason: { type: 'string' },
    summary: { type: 'string' },
  },
  required: ['planPath', 'testFiles', 'redReason'],
}

const GREEN_SCHEMA = {
  type: 'object',
  properties: {
    implementedFiles: { type: 'array', items: { type: 'string' } },
    buildPass: { type: 'boolean' },
    testsPass: { type: 'boolean' },
    summary: { type: 'string' },
  },
  required: ['implementedFiles', 'buildPass', 'testsPass'],
}

const VERIFY_SCHEMA = {
  type: 'object',
  properties: {
    buildPass: { type: 'boolean' },
    testsPass: { type: 'boolean' },
    issues: { type: 'array', items: { type: 'string' } },
    summary: { type: 'string' },
  },
  required: ['buildPass', 'testsPass', 'issues'],
}

const REFACTOR_SCHEMA = {
  type: 'object',
  properties: {
    refactored: { type: 'boolean' },
    filesChanged: { type: 'array', items: { type: 'string' } },
    changesSummary: { type: 'string' },
    testsStillGreen: { type: 'boolean' },
  },
  required: ['refactored', 'testsStillGreen'],
}

const REVIEW_SCHEMA = {
  type: 'object',
  properties: {
    reviewPath: { type: 'string' },
    highlights: { type: 'array', items: { type: 'string' } },
  },
  required: ['reviewPath'],
}

const { step, stepName, feature, feedback } = cfg
const stepDir = `docs/temp/step-${String(step).padStart(2, '0')}-${stepName}`
const MAX_VERIFY_REFACTOR_ITERATIONS = 5

phase('Red')
const red = await agent(
  `TDD RED phase for step ${step} ("${stepName}").
Feature/requirement slice to implement this step: ${feature}
${feedback ? `Prior review feedback to incorporate into this step's plan: ${feedback}` : 'No prior feedback — this is a fresh step.'}

Create ${stepDir}/ and write PLAN.md there, then write a failing unit test for this increment. Do not write production code beyond a compilable stub. Verify the test is actually red (build/run it) before returning.`,
  { label: 'red', phase: 'Red', schema: RED_SCHEMA, agentType: 'tdd-red' }
)
log(`RED done: ${red?.testFiles?.length ?? 0} test file(s) written, plan at ${red?.planPath}`)

phase('Green')
let green = await agent(
  `TDD GREEN phase for step ${step} ("${stepName}").
Plan: ${red.planPath}
Red test file(s): ${JSON.stringify(red.testFiles)}

Implement the minimal production code needed to make the red test(s) pass, following the plan. Build and run the full test suite yourself before returning.`,
  { label: 'green', phase: 'Green', schema: GREEN_SCHEMA, agentType: 'tdd-green' }
)
log(`GREEN done: buildPass=${green.buildPass} testsPass=${green.testsPass}`)

let verify = null
let refactor = null
let iterations = 0

while (iterations < MAX_VERIFY_REFACTOR_ITERATIONS) {
  iterations++

  verify = await agent(
    `TDD VERIFIER phase for step ${step} ("${stepName}"), iteration ${iterations}.
Plan: ${red.planPath}

Independently build the whole project and run the FULL test suite. Confirm the behavior from PLAN.md is genuinely implemented (not faked/hardcoded). Report precise issues if any.`,
    { label: `verify-${iterations}`, phase: 'Verify & Refactor', schema: VERIFY_SCHEMA, agentType: 'tdd-verifier' }
  )
  log(`VERIFY iteration ${iterations}: buildPass=${verify.buildPass} testsPass=${verify.testsPass} issues=${verify.issues.length}`)

  if (!verify.buildPass || !verify.testsPass) {
    log(`Verifier found problems on iteration ${iterations} — sending back to green to fix.`)
    green = await agent(
      `TDD GREEN fix-up for step ${step} ("${stepName}"), iteration ${iterations}.
Plan: ${red.planPath}
Verifier found these problems: ${JSON.stringify(verify.issues)}

Fix the implementation so the build succeeds and every test passes. Do not change the test's intent.`,
      { label: `green-fix-${iterations}`, phase: 'Verify & Refactor', schema: GREEN_SCHEMA, agentType: 'tdd-green' }
    )
    continue
  }

  refactor = await agent(
    `TDD REFACTOR phase for step ${step} ("${stepName}"), iteration ${iterations}.
Plan: ${red.planPath}

Tests are currently passing. Look for genuine refactoring opportunities in the code touched by this step, without changing behavior or scope. If you change anything, re-run the full test suite yourself and confirm it's still green. If there's nothing worth refactoring, make no changes and say so.`,
    { label: `refactor-${iterations}`, phase: 'Verify & Refactor', schema: REFACTOR_SCHEMA, agentType: 'tdd-refactor' }
  )
  log(`REFACTOR iteration ${iterations}: refactored=${refactor.refactored} testsStillGreen=${refactor.testsStillGreen}`)

  if (!refactor.refactored) {
    log(`Nothing left to refactor after ${iterations} iteration(s); verification clean — proceeding to review.`)
    break
  }
  if (!refactor.testsStillGreen) {
    log(`Refactor iteration ${iterations} left tests red — looping back to verifier.`)
    continue
  }
  log(`Refactor iteration ${iterations} made changes and stayed green — re-verifying once more.`)
}

phase('Review Prep')
const review = await agent(
  `Prepare a REVIEW package for step ${step} ("${stepName}") at ${stepDir}/.
Plan: ${red.planPath}
Final verifier report: ${JSON.stringify(verify)}
Final refactor report: ${JSON.stringify(refactor)}

Write ${stepDir}/REVIEW.md summarizing what was implemented, how it maps to PLAN.md, what refactoring happened, and current test status. Do not approve or reject it yourself.`,
  { label: 'review-prep', phase: 'Review Prep', schema: REVIEW_SCHEMA, agentType: 'tdd-review' }
)
log(`REVIEW prep done: ${review.reviewPath}`)

return {
  step,
  stepName,
  stepDir,
  planPath: red.planPath,
  testFiles: red.testFiles,
  red,
  green,
  verify,
  refactor,
  review,
  iterations,
}
