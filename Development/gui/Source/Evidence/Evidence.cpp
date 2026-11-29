/*
******************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: Evidence.cpp
* Description: The evidence report's two dialogs.
*
* ----------------------------------------------------------------------------
* Change history:
* Date        | Author             | Change
* 26.09.2026    Zaikin I.            Draft
* 26.09.2026    Zaikin I.            No run while the last document cannot be deleted
* 18.10.2026    Zaikin I.            The project's name, asked for like the rest
* ****************************************************************************
*/

#include "Evidence.hpp"
#include <Document.hpp>
#include <Platform.hpp>

#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

#include <algorithm>
#include <string>
#include <system_error>

namespace mind_the_ast::ui
{
    namespace
    {
        /** @brief Width of the asking dialog, in unscaled pixels. */
        constexpr float kAskWidth = 720.0f;

        /** @brief Tallest it is drawn, in unscaled pixels. */
        constexpr float kAskHeight = 600.0f;

        /** @brief Width of the answering dialog. */
        constexpr float kAnswerWidth = 600.0f;

        /** @brief Tallest it is drawn. */
        constexpr float kAnswerHeight = 330.0f;

        /** @brief Width of a short field: the date and the issue number. */
        constexpr float kShortField = 160.0f;

        /** @brief Width of the revision field and the project's name. */
        constexpr float kLongField = 380.0f;

        /** @brief The asking dialog's title, which is also its ImGui id. */
        constexpr const char* kAskTitle = "Produce the evidence report";

        /** @brief The answering dialog's. */
        constexpr const char* kAnswerTitle = "The evidence report";

        /**
         * @brief ImGui's own signature for the date field's filter.
         * @param data The callback data.
         * @return Zero to accept, one to refuse the character.
         */
        int date_field(ImGuiInputTextCallbackData* data)
        {
            return static_cast<int>(Document::DateField(data));
        }

        /**
         * @brief Digits and nothing else, at the keystroke.
         *
         * Not `ImGuiInputTextFlags_CharsDecimal`, which lets `.`, `+`, `-`, `*`
         * and `/` through: an issue number is a whole number and nothing else
         * is ever typed into it on purpose.
         *
         * @param data The callback data.
         * @return Zero to accept, one to refuse the character.
         */
        int digits_only(ImGuiInputTextCallbackData* data)
        {
            if ((data->EventChar >= '0') && (data->EventChar <= '9'))
            {
                return 0;
            }

            return 1;
        }

        /**
         * @brief A line of text in one colour.
         * @param colour Packed colour.
         * @param text   What it says.
         */
        void accented(unsigned int colour, const char* text)
        {
            ImGui::PushStyleColor(ImGuiCol_Text, colour);
            ImGui::TextUnformatted(text);
            ImGui::PopStyleColor();
        }

        /**
         * @brief A field's label, and the sentence beside it.
         * @param label What the field is.
         * @param note  What to put in it, dimmed.
         * @param wrap  Where the sentence wraps.
         */
        void field_label(const char* label, const char* note, float wrap)
        {
            ImGui::TextUnformatted(label);
            ImGui::PushTextWrapPos(wrap);
            ImGui::TextDisabled("%s", note);
            ImGui::PopTextWrapPos();
        }

        /**
         * @brief Put a dialog in the middle of the window, at a size that fits it.
         * @param width  How wide it wants to be.
         * @param height How tall it wants to be.
         * @return The width it was given.
         */
        float centre_dialog(float width, float height)
        {
            const ImGuiViewport* viewport = ImGui::GetMainViewport();

            ImGui::SetNextWindowPos(ImVec2(viewport->WorkPos.x + (viewport->WorkSize.x * 0.5f),
                                           viewport->WorkPos.y + (viewport->WorkSize.y * 0.5f)),
                                    ImGuiCond_Always, ImVec2(0.5f, 0.5f));

            /* Sized to fit the window rather than to the content, for the reason
               the raw-source dialog gives: the form scrolls, and the buttons
               under it never leave the dialog. */
            const float fitted_width  = std::min(width, viewport->WorkSize.x - 60.0f);
            const float fitted_height = std::min(height, viewport->WorkSize.y - 60.0f);

            ImGui::SetNextWindowSize(ImVec2(fitted_width, fitted_height), ImGuiCond_Always);

            return fitted_width;
        }

        /**
         * @brief How much of a dialog the row of buttons under its form takes.
         *
         * Added up from the style rather than guessed at: three gaps (form to
         * rule, rule to air, air to buttons), the rule and the air themselves,
         * the buttons, and the window's own padding under them. A round figure
         * that came out short put a scrollbar on the dialog itself.
         *
         * @return The height, in pixels.
         */
        float footer_height()
        {
            const ImGuiStyle& style = ImGui::GetStyle();

            return ImGui::GetFrameHeight() + (style.ItemSpacing.y * 3.0f) + 5.0f +
                   style.WindowPadding.y + 1.0f;
        }

        /**
         * @brief A path as a line of the dialog shows it.
         * @param path The path.
         * @return It, as UTF-8, with forward slashes.
         */
        std::string shown(const std::filesystem::path& path)
        {
            std::string text = Platform::ToUtf8(path);

            std::replace(text.begin(), text.end(), '\\', '/');

            return text;
        }

        /**
         * @brief A `--profile=` value as a sentence of the dialog names it.
         * @param value What the flag is given; empty when it is not passed.
         * @return A shipped plan's name, a plan file's name, or what no flag means.
         */
        std::string plan_named(const std::string& value)
        {
            if (value.empty())
            {
                return "the project's own plan, or none";
            }

            /* A shipped plan's name has no directory, so this leaves it as it is
               and shortens a path to the file it names. */
            return "'" + Platform::ToUtf8(Platform::FromUtf8(value).filename()) + "'";
        }
    } // namespace

    bool Evidence::IssueNumber(const std::string& text)
    {
        if (text.empty())
        {
            return true;
        }

        if ((text.size() > 9U) || (text.front() == '0'))
        {
            return false;
        }

        return text.find_first_not_of("0123456789") == std::string::npos;
    }

    void Evidence::Ask(const Configuration& run)
    {
        /* Empty, every time. Last issue's date is not this issue's, and a field
           that arrives filled in is a field a reader signs without reading. */
        typed     = EvidenceIssue();
        previewed = EvidenceIssue();
        command.clear();

        built   = false;
        asking  = true;
        showing = false;
        imports = (run.input == Input::Solution) || (run.input == Input::VcxProject);
        subject = Platform::ToUtf8(run.subject.filename());
    }

    bool Evidence::DrawAsk(bool dark, Window* window, const Analysis& run, EvidenceIssue& issue)
    {
        if (!asking)
        {
            return false;
        }

        bool accepted = false;

        ImGui::OpenPopup(kAskTitle);

        const float dialog_width = centre_dialog(kAskWidth, kAskHeight);

        if (!ImGui::BeginPopupModal(kAskTitle, nullptr,
                                    ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                                        ImGuiWindowFlags_NoSavedSettings))
        {
            return false;
        }

        ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + dialog_width - 30.0f);
        ImGui::TextDisabled(
            "The analyser runs this project again, configured as the run on screen was and "
            "reading the deviation records the project holds now, and writes the compliance "
            "evidence beside its reports: mind-the-ast-evidence.pdf, the "
            "document for signature, and mind-the-ast-evidence.json. It is a new run, not an export "
            "of this one — the page is reloaded from what it writes, so the figures on "
            "screen are the ones the document states.");
        ImGui::PopTextWrapPos();

        /* The one setting that can differ from the run on screen without a run
           in between: a plan chosen in the standard-and-plan window over the
           project page is kept for the next run and starts none. That next run
           is this one, so the reader is told rather than assured that nothing
           has changed -- the document states the plan it was judged against. */
        if (run.Judgement() != run.Configured().plan)
        {
            ImGui::Dummy(ImVec2(1.0f, 6.0f));
            ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + dialog_width - 30.0f);
            ImGui::PushStyleColor(ImGuiCol_Text, Palette::Color(Accent::Required, dark));
            ImGui::TextWrapped(
                "The plan was changed after the run on screen: this run is judged "
                "against %s, where that one was judged against %s. The document "
                "and the page after it state the new plan.",
                plan_named(run.Judgement()).c_str(), plan_named(run.Configured().plan).c_str());
            ImGui::PopStyleColor();
            ImGui::PopTextWrapPos();
        }

        ImGui::Dummy(ImVec2(1.0f, 8.0f));
        ImGui::Separator();
        ImGui::Dummy(ImVec2(1.0f, 8.0f));

        const float footer = footer_height();

        ImGui::BeginChild("##evidenceform", ImVec2(0.0f, -footer));

        /* The form's own right edge, taken inside the form and before anything
           is placed in it. */
        const float wrap = ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x;

        /* First, as page 1 states it first. Never filled in from the folder's or
           the database's name: a project's name is what its people call it, and a
           directory's is what a checkout happened to be called (E1). */
        field_label("Project name",
                    "The project's name as the document should state it, on page 1 and at "
                    "the head of every page. Nothing is filled in for you. Left empty, the "
                    "document says it is not stated.",
                    wrap);

        ImGui::SetNextItemWidth(std::min(kLongField, wrap - ImGui::GetCursorPosX()));
        ImGui::InputTextWithHint("##projectname", "not stated", &typed.project);

        ImGui::Dummy(ImVec2(1.0f, 10.0f));

        field_label("Issue date",
                    "The day this issue of the document is signed, as dd-mm-yyyy. Nothing is "
                    "filled in for you: the analyser would take today's date from the clock, "
                    "and a document is issued on a day somebody decides.",
                    wrap);

        ImGui::SetNextItemWidth(kShortField);
        ImGui::InputTextWithHint("##issuedate", "DD-MM-YYYY", &typed.date,
                                 ImGuiInputTextFlags_CallbackCharFilter |
                                     ImGuiInputTextFlags_CallbackEdit,
                                 &date_field);

        const bool date_ok = Document::IsDate(typed.date);

        /* Said only of a date typed in full: half a date is a date being
           typed, and telling somebody mid-keystroke that it is wrong is noise. */
        if ((typed.date.size() == 10U) && !date_ok)
        {
            ImGui::SameLine(0.0f, 12.0f);
            ImGui::AlignTextToFramePadding();
            accented(Palette::Color(Accent::Required, dark), "not a day that exists");
        }

        ImGui::Dummy(ImVec2(1.0f, 10.0f));

        field_label("Issue number",
                    "A whole number from 1. Left empty, the document says the issue is not "
                    "stated.",
                    wrap);

        ImGui::SetNextItemWidth(kShortField);
        ImGui::InputTextWithHint("##issuenumber", "not stated", &typed.number,
                                 ImGuiInputTextFlags_CallbackCharFilter, &digits_only);

        const bool number_ok = IssueNumber(typed.number);

        if (!number_ok)
        {
            ImGui::SameLine(0.0f, 12.0f);
            ImGui::AlignTextToFramePadding();
            accented(Palette::Color(Accent::Required, dark),
                     "a whole number from 1, no leading zero");
        }

        ImGui::Dummy(ImVec2(1.0f, 10.0f));

        field_label("Revision",
                    "The revision of the source analysed, as your project names one — a tag, a "
                    "commit, a baseline. Nothing reads version control. Left empty, the "
                    "document says it is not stated.",
                    wrap);

        ImGui::SetNextItemWidth(std::min(kLongField, wrap - ImGui::GetCursorPosX()));
        ImGui::InputTextWithHint("##revision", "not stated", &typed.revision);

        /* The database the document digests is the one this window derived, in
           its own `.mind-the-ast/ui/`, and it names this machine's paths — so the
           document identifies a file no pipeline has. */
        if (imports)
        {
            ImGui::Dummy(ImVec2(1.0f, 12.0f));
            ImGui::PushTextWrapPos(wrap);
            ImGui::PushStyleColor(ImGuiCol_Text, Palette::Color(Accent::Required, dark));
            ImGui::TextWrapped(
                "%s was taken in as a Visual Studio file, so the compilation database this "
                "document identifies is one this window generated, in .mind-the-ast/ui/. A pipeline "
                "reproduces the document only from a compilation database written by "
                "'mind-the-ast import' and committed with the project.",
                subject.c_str());
            ImGui::PopStyleColor();
            ImGui::PopTextWrapPos();
        }

        /* Rebuilt when what was typed changes, never per frame: building it asks
           the filesystem whether the project has recorded anything. */
        if (!built || (typed.date != previewed.date) || (typed.number != previewed.number) ||
            (typed.project != previewed.project) || (typed.revision != previewed.revision))
        {
            previewed = typed;
            command   = run.EvidenceCommand(typed);
            built     = true;
        }

        ImGui::Dummy(ImVec2(1.0f, 12.0f));
        field_label("The command that will run",
                    "Verbatim, as the analyser will receive it. Once the run has written its "
                    "report it is on the settings page as the command that ran; a run that "
                    "writes none leaves it at the top of last-run.log.",
                    wrap);

        if (window != nullptr)
        {
            ImGui::PushFont(window->FontMono(), Window::kMonoSize);
        }

        ImGui::PushTextWrapPos(wrap);
        ImGui::TextUnformatted(command.empty() ? "(there is no run to repeat)"
                                               : command.c_str());
        ImGui::PopTextWrapPos();

        if (window != nullptr)
        {
            ImGui::PopFont();
        }

        ImGui::EndChild();

        ImGui::Separator();
        ImGui::Dummy(ImVec2(1.0f, 4.0f));

        const bool ready = date_ok && number_ok && !command.empty();

        ImGui::BeginDisabled(!ready);

        if (ImGui::Button("Produce", ImVec2(140.0f, 0.0f)))
        {
            issue    = typed;
            accepted = true;
            asking   = false;

            ImGui::CloseCurrentPopup();
        }

        ImGui::EndDisabled();

        ImGui::SameLine();

        if (ImGui::Button("Cancel", ImVec2(110.0f, 0.0f)))
        {
            asking = false;

            ImGui::CloseCurrentPopup();
        }

        if (!date_ok)
        {
            ImGui::SameLine(0.0f, 12.0f);
            ImGui::AlignTextToFramePadding();
            ImGui::TextDisabled("The document needs its issue date.");
        }

        ImGui::EndPopup();

        return accepted;
    }

    bool Evidence::OpenDocument()
    {
        std::string problem;

        if (Platform::OpenWithSystem(document, problem))
        {
            opened = "It has been handed to this computer's PDF viewer.";

            return true;
        }

        opened = "It could not be opened from here: " + problem + ". It is at the path below.";

        return false;
    }

    void Evidence::Finished(const Analysis& run)
    {
        asking  = false;
        showing = true;
        exists  = false;

        headline.clear();
        detail.clear();
        opened.clear();

        document.clear();
        log.clear();
        blocking.clear();

        if (!run.ReportDir().empty())
        {
            std::error_code error;

            document = run.ReportDir() / Analysis::kEvidencePdfName;
            log      = run.ReportDir() / "last-run.log";
            exists   = std::filesystem::is_regular_file(document, error) && !error;
        }

        if (run.State() == RunState::Failed)
        {
            accent   = Accent::Mandatory;
            headline = "The analyser could not be started, so no document exists.";
            detail   = run.Problem();
            exists   = false;

            return;
        }

        const int32_t code = run.ExitCode();

        if (((code == 0) || (code == 1)) && exists)
        {
            /* The verdict is not restated here: it is the project bar's, in its
               own colour, and the document states it in its own words. */
            accent   = Accent::Ok;
            headline = "The evidence document is written, and the page behind this is the run "
                       "it states.";

            OpenDocument();

            return;
        }

        if ((code == 3) && exists)
        {
            /* The analyser writes an incomplete run's evidence on purpose
               (decision 4 of the plan), marked as having no verdict. */
            accent   = Accent::Required;
            headline = "The run did not complete. The document it wrote says so, and carries "
                       "no verdict.";
            detail   = "Some of the project was not analysed. The page behind this says how "
                       "much, in the analyser's own words.";

            OpenDocument();

            return;
        }

        accent = Accent::Mandatory;
        exists = false;

        switch (code)
        {
        case 0:
        case 1:
            /* Not expected: the analyser writes both evidence files or neither
               and exits 3 when it cannot. Said as it stands rather than guessed at. */
            headline = "The run finished, but wrote no evidence document.";
            break;

        case 2:
            headline = "The analyser refused the command as a usage error, and no document "
                       "exists.";
            break;

        case 3:
            headline = "The run did not complete — it failed, or it was stopped — and no "
                       "document exists.";
            break;

        default:
            headline = "The analyser did not return one of its own exit codes (it exited " +
                       std::to_string(static_cast<int>(code)) + "), and no document exists.";
            break;
        }

        detail = "What the analyser said is in last-run.log, at the path below.";
    }

    void Evidence::Refused(const std::filesystem::path& survivor)
    {
        asking  = false;
        showing = true;
        exists  = false;

        accent   = Accent::Mandatory;
        headline = "No run was started: the last evidence document could not be deleted.";
        detail   = "It is most likely open in another program — a PDF viewer holds the file "
                   "while it shows it. Close it there and produce the report again. A run "
                   "started beside it could not replace it, and would leave the earlier "
                   "issue where this one's belongs. The page behind this is unchanged.";

        opened.clear();
        document.clear();
        log.clear();

        blocking = survivor;
    }

    void Evidence::DrawOutcome(bool dark, Window* window)
    {
        if (!showing)
        {
            return;
        }

        ImGui::OpenPopup(kAnswerTitle);

        centre_dialog(kAnswerWidth, kAnswerHeight);

        if (!ImGui::BeginPopupModal(kAnswerTitle, nullptr,
                                    ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                                        ImGuiWindowFlags_NoSavedSettings))
        {
            return;
        }

        const float footer = footer_height();

        ImGui::BeginChild("##evidenceanswer", ImVec2(0.0f, -footer));

        const float wrap = ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x;

        ImGui::PushTextWrapPos(wrap);
        ImGui::PushStyleColor(ImGuiCol_Text, Palette::Color(accent, dark));
        ImGui::TextWrapped("%s", headline.c_str());
        ImGui::PopStyleColor();

        if (!detail.empty())
        {
            ImGui::Dummy(ImVec2(1.0f, 6.0f));
            ImGui::TextDisabled("%s", detail.c_str());
        }

        if (!opened.empty())
        {
            ImGui::Dummy(ImVec2(1.0f, 6.0f));
            ImGui::TextDisabled("%s", opened.c_str());
        }

        ImGui::PopTextWrapPos();

        const std::filesystem::path& where = exists              ? document
                                             : !blocking.empty() ? blocking
                                                                 : log;

        if (!where.empty())
        {
            ImGui::Dummy(ImVec2(1.0f, 10.0f));

            if (window != nullptr)
            {
                ImGui::PushFont(window->FontMono(), Window::kMonoSize);
            }

            ImGui::PushTextWrapPos(wrap);
            ImGui::TextUnformatted(shown(where).c_str());
            ImGui::PopTextWrapPos();

            if (window != nullptr)
            {
                ImGui::PopFont();
            }
        }

        ImGui::EndChild();

        ImGui::Separator();
        ImGui::Dummy(ImVec2(1.0f, 4.0f));

        if (exists)
        {
            if (ImGui::Button("Open it again"))
            {
                OpenDocument();
            }

            ImGui::SameLine();
        }

        if (ImGui::Button("Close", ImVec2(110.0f, 0.0f)))
        {
            showing = false;

            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }
} // namespace mind_the_ast::ui
