#include "llvm/IR/Function.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/PassManager.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Passes/PassPlugin.h"
#include "llvm/Support/raw_ostream.h"

using namespace llvm;

namespace {

struct ArithmeticSimplification
    : PassInfoMixin<ArithmeticSimplification> {

    PreservedAnalyses run(
        Function &F,
        FunctionAnalysisManager &AM) {

        bool Changed = false;

        for (BasicBlock &BB : F) {

            for (auto It = BB.begin();
                 It != BB.end();) {

                Instruction &I = *It++;

                auto *BO = dyn_cast<BinaryOperator>(&I);

                if (!BO)
                    continue;

                Value *Replacement = nullptr;

                Value *LHS = BO->getOperand(0);
                Value *RHS = BO->getOperand(1);

                // x + 0 = x
                if (BO->getOpcode() == Instruction::Add) {

                    if (auto *C =
                            dyn_cast<ConstantInt>(RHS)) {

                        if (C->isZero())
                            Replacement = LHS;
                    }

                    if (auto *C =
                            dyn_cast<ConstantInt>(LHS)) {

                        if (C->isZero())
                            Replacement = RHS;
                    }
                }

                // x * 1 = x
                if (BO->getOpcode() == Instruction::Mul) {

                    if (auto *C =
                            dyn_cast<ConstantInt>(RHS)) {

                        if (C->isOne())
                            Replacement = LHS;
                    }

                    if (auto *C =
                            dyn_cast<ConstantInt>(LHS)) {

                        if (C->isOne())
                            Replacement = RHS;
                    }
                }

                if (Replacement) {

                    errs() << "Simplifying: " << I << "\n";

                    I.replaceAllUsesWith(Replacement);

                    I.eraseFromParent();

                    Changed = true;
                }
            }
        }

        return Changed
            ? PreservedAnalyses::none()
            : PreservedAnalyses::all();
    }
};

} // namespace

extern "C" LLVM_ATTRIBUTE_WEAK
PassPluginLibraryInfo llvmGetPassPluginInfo() {

    return {
        LLVM_PLUGIN_API_VERSION,
        "ArithmeticSimplification",
        LLVM_VERSION_STRING,

        [](PassBuilder &PB) {

            PB.registerPipelineParsingCallback(

                [](StringRef Name,
                   FunctionPassManager &FPM,
                   ArrayRef<PassBuilder::PipelineElement>) {

                    if (Name == "arithmetic-simplify") {

                        FPM.addPass(
                            ArithmeticSimplification());

                        return true;
                    }

                    return false;
                }
            );
        }
    };
}
