// rea decompile_all
// name: FUN_006c8574
// address: 0x6c8574
// body: available
// range: 0x6c8574-0x6c8720 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x6c8593 (push 0x6c8721 followed by fs-segment stack chaining); handler 0x6c8721 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006c8574(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 unaff_EBX;
  undefined4 unaff_ESI;
  int *in_FS_OFFSET;
  bool bVar4;
  float10 in_ST0;
  float10 fVar5;
  float10 in_ST1;
  float10 in_ST2;
  float10 in_ST3;
  float10 in_ST4;
  undefined2 local_28;
  undefined2 uStack_26;
  int local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined4 local_10;
  undefined8 local_c;
  
  local_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = 4;
  do {
    local_c = (double)((ulonglong)local_c & 0xffffffff);
    local_10 = local_10 + -1;
  } while (local_10 != 0);
  local_20 = &LAB_006c8721;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&local_24;
  local_28 = 0x859f;
  uStack_26 = 0x6c;
  FUN_006c82bc(param_1);
  local_28 = 0x85b2;
  uStack_26 = 0x6c;
  FUN_0042a880(*(undefined4 *)(param_1 + 0x394),&DAT_006c8738,&local_10);
  bVar4 = local_10 == 0;
  fVar5 = in_ST0;
  if (bVar4) {
    local_28 = 0x85bf;
    uStack_26 = 0x6c;
    FUN_006c8810(param_1);
    local_28 = 0x85c9;
    uStack_26 = 0x6c;
    fVar5 = in_ST1;
    in_ST1 = in_ST2;
    in_ST2 = in_ST3;
    in_ST3 = in_ST4;
    FUN_006e7914(PTR_DAT_006cc700);
    local_28 = (undefined2)((unkuint10)in_ST0 >> 0x40);
    FUN_0040f778((int)register0x00000010 + -0x14);
    local_28 = 0x85eb;
    uStack_26 = 0x6c;
    FUN_0042afa4(*(undefined4 *)(param_1 + 0x394),&DAT_006c8738,unaff_EBX);
  }
  local_28 = 0x85f7;
  uStack_26 = 0x6c;
  FUN_006e7914(PTR_DAT_006cc700);
  local_28 = (undefined2)((unkuint10)fVar5 >> 0x40);
  FUN_0042a880(*(undefined4 *)(param_1 + 0x394),&DAT_006c8738,(int)register0x00000010 + -0x18,
               SUB104(fVar5,0),(int)((unkuint10)fVar5 >> 0x20));
  FUN_0040f978(unaff_ESI);
  local_c = (double)in_ST1;
  local_28 = 0x8627;
  uStack_26 = 0x6c;
  FUN_006e7914(PTR_DAT_006cc700);
  local_28 = (undefined2)((ulonglong)(double)in_ST2 >> 0x20);
  uStack_26 = (undefined2)((ulonglong)(double)in_ST2 >> 0x30);
  cVar2 = FUN_004ad3b4();
  if (cVar2 == '\0') {
    local_28 = 0x8647;
    uStack_26 = 0x6c;
    FUN_006e7914(PTR_DAT_006cc700);
    local_28 = (undefined2)((unkuint10)in_ST3 >> 0x40);
    FUN_0040f778(&local_1c);
    local_28 = 0x8669;
    uStack_26 = 0x6c;
    FUN_0042afa4(*(undefined4 *)(param_1 + 0x394),&DAT_006c8738,local_1c);
    local_28 = 0x867e;
    uStack_26 = 0x6c;
    FUN_0042afa4(*(undefined4 *)(param_1 + 0x394),s_LoginCnt_006c8750,&DAT_006c8744);
    local_28 = 0x8690;
    uStack_26 = 0x6c;
    FUN_0042afa4(*(undefined4 *)(param_1 + 0x394),s_ServerList_006c8764,0);
    if (!bVar4) {
      local_28 = 0x869b;
      uStack_26 = 0x6c;
      FUN_006c8770(param_1);
    }
  }
  local_28 = 0x86ae;
  uStack_26 = 0x6c;
  FUN_0042a880(*(undefined4 *)(param_1 + 0x394),s_LoginCnt_006c8750,&local_20);
  local_28 = 0x86bb;
  uStack_26 = 0x6c;
  uVar3 = FUN_0040d250(local_20,1);
  *(undefined4 *)PTR_DAT_00786e60 = uVar3;
  local_28 = 0x86d0;
  uStack_26 = 0x6c;
  FUN_00403394(2,&local_24);
  if (local_24 == 0) {
    *(int *)PTR_DAT_00786e60 = *(int *)PTR_DAT_00786e60 + 1;
    local_28 = 0x86ec;
    uStack_26 = 0x6c;
    FUN_0040d0a8(*(undefined4 *)PTR_DAT_00786e60,&local_28);
    uVar3 = CONCAT22(uStack_26,local_28);
    local_28 = 0x86ff;
    uStack_26 = 0x6c;
    FUN_0042afa4(*(undefined4 *)(param_1 + 0x394),s_LoginCnt_006c8750,uVar3);
  }
  local_28 = 0x8706;
  uStack_26 = 0x6c;
  FUN_006c6f40(param_1);
  puVar1 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_006c8728;
  local_20 = (undefined1 *)0x6c8720;
  FUN_00405300(&local_28,7,puVar1);
  return;
}

